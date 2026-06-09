# pip install ultralytics supervision opencv-python numpy matplotlib
# pip install git+https://github.com/facebookresearch/sam2.git
# wget https://dl.fbaipublicfiles.com/segment_anything_2/092824/sam2.1_hiera_large.pt
# bild truck.jpg muss im verzeichnis segmentation sein


import cv2
import numpy as np
import torch
from ultralytics import YOLO
from sam2.build_sam import build_sam2
from sam2.sam2_image_predictor import SAM2ImagePredictor

# ── Config
IMAGE_PATH    = "truck.jpg"
OUTPUT_PATH   = "output_truck_mask.jpg"
SAM2_CKPT     = "sam2.1_hiera_large.pt"
SAM2_CFG      = "configs/sam2.1/sam2.1_hiera_l.yaml"
DEVICE        = "cuda" if torch.cuda.is_available() else "cpu"

TRUCK_CLASSES  = {7: "truck", 8: "bus"}
CONF_THRESHOLD = 0.3

# ── Diagonal line: define two points (x, y) you pick from your image
LINE_P1 = (330,   0)   # left side of image
LINE_P2 = (830, 1042)   # right side of image
# ─────────────────────────────────────────────────────────────

def line_y_at_x(x, p1, p2):
    """Return the y value on the line at a given x."""
    x1, y1 = p1
    x2, y2 = p2
    slope = (y2 - y1) / (x2 - x1)
    return y1 + slope * (x - x1)

def check_mask_vs_line(mask, p1, p2):
    """
    Check whether the BOTTOM HALF of the mask crosses below the diagonal line.
    Returns a dict with crossing info.
    """
    mask = mask.astype(bool)
    ys, xs = np.where(mask)

    if len(xs) == 0:
        return None

    # Only look at the bottom 40% of the mask
    y_min, y_max = ys.min(), ys.max()
    mid_y = y_min + (y_max - y_min) * 0.6
    bottom_half = ys >= mid_y

    xs_bottom = xs[bottom_half]
    ys_bottom = ys[bottom_half]

    if len(xs_bottom) == 0:
        return None

    # For each pixel in bottom half, compute where the line is at that x
    line_ys = np.array([line_y_at_x(x, p1, p2) for x in xs_bottom])

    # Pixels that are BELOW the line (higher y = lower in image)
    pixels_below = np.sum(ys_bottom > line_ys)
    ratio_below  = pixels_below / len(xs_bottom)

    return {
        "pixels_below_line":  int(pixels_below),
        "total_bottom_pixels": len(xs_bottom),
        "ratio_below":        ratio_below,           # 0.0 – 1.0
        "any_below":          pixels_below > 0,
        "mostly_below":       ratio_below > 0.5,     # majority over line
        "fully_below":        ratio_below > 0.95,
    }

def draw_line(image, p1, p2, color=(0, 0, 255), thickness=2):
    """Draw the diagonal reference line on the image."""
    h, w = image.shape[:2]
    # Extend line to full image width
    x_start, x_end = 0, w
    y_start = int(line_y_at_x(x_start, p1, p2))
    y_end   = int(line_y_at_x(x_end,   p1, p2))
    cv2.line(image, (x_start, y_start), (x_end, y_end), color, thickness)
    return image

def load_models():
    yolo = YOLO("yolov8l.pt")
    sam2_model = build_sam2(SAM2_CFG, SAM2_CKPT, device=DEVICE)
    predictor  = SAM2ImagePredictor(sam2_model)
    return yolo, predictor

def detect_trucks(yolo, image_bgr):
    results = yolo(image_bgr, conf=CONF_THRESHOLD, verbose=False)[0]
    truck_boxes = []
    for box in results.boxes:
        cls_id = int(box.cls[0])
        if cls_id in TRUCK_CLASSES:
            x1, y1, x2, y2 = box.xyxy[0].tolist()
            truck_boxes.append({
                "bbox_xyxy": [x1, y1, x2, y2],
                "label":     TRUCK_CLASSES[cls_id],
                "conf":      float(box.conf[0]),
            })
    return truck_boxes


def segment_trucks(predictor, image_rgb, truck_boxes):
    predictor.set_image(image_rgb)
    all_masks = []
    for det in truck_boxes:
        x1, y1, x2, y2 = det["bbox_xyxy"]
        input_box = np.array([x1, y1, x2, y2])
        masks, scores, _ = predictor.predict(
            point_coords=None,
            point_labels=None,
            box=input_box[None, :],
            multimask_output=False,
        )
        all_masks.append({
            "mask":  masks[0],
            "score": float(scores[0]),
            "label": det["label"],
            "conf":  det["conf"],
            "bbox":  det["bbox_xyxy"],
        })
    return all_masks


def draw_results(image_bgr, masks, line_results):
    overlay = image_bgr.copy()

    for m, line_res in zip(masks, line_results):
        mask = m["mask"].astype(bool)

        # red if crossing line, green if Ok
        crossing = line_res and line_res["any_below"]
        mask_color = (0, 0, 200) if crossing else (0, 200, 0)

        colored = np.zeros_like(image_bgr)
        colored[mask] = mask_color
        overlay = cv2.addWeighted(overlay, 1.0, colored, 0.45, 0)

        x1, y1, x2, y2 = [int(v) for v in m["bbox"]]
        cv2.rectangle(overlay, (x1, y1), (x2, y2), mask_color, 2)

        # Status text
        if line_res:
            status = "OVER LINE" if crossing else "OK"
            pct    = f"{line_res['ratio_below']*100:.1f}% below"
            label  = f"{m['label']} {m['conf']:.2f} | {status} ({pct})"
        else:
            label = f"{m['label']} {m['conf']:.2f}"

        cv2.putText(overlay, label, (x1, y1 - 8),
                    cv2.FONT_HERSHEY_SIMPLEX, 0.6, mask_color, 2)

    # Draw the reference line on top
    draw_line(overlay, LINE_P1, LINE_P2)

    return overlay


# ── Main ─────────────────────────────────────────────────────
if __name__ == "__main__":
    image_bgr = cv2.imread(IMAGE_PATH)
    image_rgb = cv2.cvtColor(image_bgr, cv2.COLOR_BGR2RGB)

    print("Loading models...")
    yolo, predictor = load_models()

    print("Detecting trucks with YOLO...")
    truck_boxes = detect_trucks(yolo, image_bgr)
    print(f"  Found {len(truck_boxes)} truck(s)")

    if not truck_boxes:
        print("No trucks detected. Try lowering CONF_THRESHOLD.")
    else:
        print("Segmenting with SAM2...")
        masks = segment_trucks(predictor, image_rgb, truck_boxes)

        line_results = []
        for i, m in enumerate(masks):
            line_res = check_mask_vs_line(m["mask"], LINE_P1, LINE_P2)
            line_results.append(line_res)

            print(f"\nTruck {i+1} [{m['label']}]:")
            if line_res:
                print(f"  Pixels below line : {line_res['pixels_below_line']} / {line_res['total_bottom_pixels']}")
                print(f"  Ratio below       : {line_res['ratio_below']*100:.1f}%")
                print(f"  Any below line    : {line_res['any_below']}")
                print(f"  Mostly below      : {line_res['mostly_below']}")
                if line_res["any_below"]:
                    print("  ⚠️  TRUCK IS OVER THE LINE")
                else:
                    print("  ✅  Truck is clear of the line")

        result_img = draw_results(image_bgr, masks, line_results)
        cv2.imwrite(OUTPUT_PATH, result_img)
        print(f"\nSaved: {OUTPUT_PATH}")