# pip install ultralytics supervision opencv-python numpy matplotlib
import sys

import cv2
import numpy as np
from ultralytics import YOLO
from mask_utils import check_mask_vs_line
import json
import os

# ── Config
# IMAGE_PATH    = "truck.jpg"
#OUTPUT_PATH = "output_truck_mask.jpg"
CALIB_FILE = os.path.join(os.path.dirname(__file__), "scale_data/scale_line.json")


# ── COCO Datensatz Klassenliste aus coco.yaml
TRUCK_CLASSES = {7: "truck", 5: "bus"}
CONF_THRESHOLD = 0.3

# ─────────────────────────────────────────────────────────────

response_bool = True

def line_y_at_x(x, p1, p2):
    x1, y1 = p1
    x2, y2 = p2
    slope = (y2 - y1) / (x2 - x1)
    return y1 + slope * (x - x1)

def draw_line(image, p1, p2, color=(0, 0, 255), thickness=2):
    h, w = image.shape[:2]
    x_start, x_end = 0, w
    y_start = int(line_y_at_x(x_start, p1, p2))
    y_end   = int(line_y_at_x(x_end,   p1, p2))
    cv2.line(image, (x_start, y_start), (x_end, y_end), color, thickness)
    return image

def draw_results(image_bgr, detections, p1, p2):
    overlay = image_bgr.copy()

    for det in detections:
        mask = det["mask"]
        line_res = det["line_res"]

        crossing = line_res and line_res["any_below"]
        mask_color = (0, 0, 200) if crossing else (0, 200, 0)

        colored = np.zeros_like(image_bgr)
        colored[mask] = mask_color
        overlay = cv2.addWeighted(overlay, 1.0, colored, 0.45, 0)

        # x1, y1, x2, y2 = det["bbox"]
        # cv2.rectangle(overlay, (x1, y1), (x2, y2), mask_color, 2)

    draw_line(overlay, p1, p2)
    return overlay


# ── Main ─────────────────────────────────────────────────────
if __name__ == "__main__":
    image_bgr = cv2.imread(sys.argv[1])
    output_path = os.path.join(os.path.dirname(__file__), "output", os.path.basename(sys.argv[1]).split('.')[0] + "_mask.jpg")

    with open(CALIB_FILE, "r") as f:
        data = json.load(f)

    p1, p2 = data["scale"]

    # print(f"Loaded scale points: {scale_points}")

    # print("Loading model...")
    yolo = YOLO("yolov8l-seg.pt")  # automatischer download

    # print("Running detection + segmentation...")
    results = yolo(image_bgr, conf=CONF_THRESHOLD, verbose=False)[0]

    detections = []
    response_bool = True
    for i, box_name in enumerate(results.boxes):
        cls_id = int(box_name.cls[0])
        if cls_id not in TRUCK_CLASSES:
            continue

        mask_raw = results.masks.data[i].cpu().numpy()  # float32, 0.0/1.0
        mask = mask_raw.astype(bool)

        # Resize mask to image size -YOLO returns downscaled masks
        h, w = image_bgr.shape[:2]
        mask = cv2.resize(
            mask.astype(np.uint8), (w, h), interpolation=cv2.INTER_NEAREST
        ).astype(bool)

        # x1, y1, x2, y2 = [int(v) for v in box_name.xyxy[0].tolist()]

        mask_uint8 = mask.astype("uint8")
        line_res = check_mask_vs_line(mask_uint8, p1, p2)

        detections.append(
            {
                "mask": mask,
                # "bbox":    (x1, y1, x2, y2),
                "label": TRUCK_CLASSES[cls_id],
                "conf": float(box_name.conf[0]),
                "line_res": line_res,
            }
        )

        # print(f"\nTruck {len(detections)} [{TRUCK_CLASSES[cls_id]}]:")
        # if line_res:
        # print(f"  Pixels below line : {line_res['pixels_below_line']} / {line_res['total_bottom_pixels']}")
        # print(f"  Ratio below       : {line_res['ratio_below']*100:.1f}%")

        # if line_res["any_below"]:
        # response_bool = False
        # print("  ⚠️  VEHICLE IS OVER THE LINE") #auskommenteirt später
        # else:
        # response_bool = True
        # print("  ✅  Vehicle is clear of the line")

        if line_res and line_res["any_below"]:
            response_bool = False

        if not detections:
            # print("No trucks detected.")
            sys.exit(1)
        else:
            result_img = draw_results(image_bgr, detections, p1, p2)
            cv2.imwrite(output_path, result_img)
            # print(f"\nSaved: {OUTPUT_PATH}")
            print(json.dumps({"result": response_bool}))


"""
    def check_mask_vs_line(mask, p1, p2):
        mask = mask.astype(bool)
        ys, xs = np.where(mask)
    
        if len(xs) == 0:
            return None
    
        #only check lower 40% of mask
        y_min, y_max = ys.min(), ys.max()
        mid_y = y_min + (y_max - y_min) * 0.6
        bottom_half = ys >= mid_y
    
        #
        xs_bottom = xs[bottom_half]
        ys_bottom = ys[bottom_half]
    
        if len(xs_bottom) == 0:
            return None
    
        line_ys = np.array([line_y_at_x(x, p1, p2) for x in xs_bottom])
        pixels_below = np.sum(ys_bottom > line_ys)
        ratio_below  = pixels_below / len(xs_bottom)
    
        return {
            "pixels_below_line":   int(pixels_below),
            "total_bottom_pixels": len(xs_bottom),
            "ratio_below":         ratio_below,
            "any_below":           pixels_below > 0,
            "fully_below":         ratio_below > 0.95,
        }
"""
