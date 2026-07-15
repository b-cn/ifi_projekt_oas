# pip install ultralytics opencv-python numpy matplotlib
import sys

import cv2
import numpy as np
from ultralytics import YOLO
from mask_utils import check_mask_vs_line
import json
import os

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
"""
Dieser Main-Block lädt ein über die Kommandozeile übergebenes Bild, liest Kalibrierungsdaten für eine Referenzlinie 
ein (CALIB_FILE) und verwendet ein YOLOv8-Segmentierungsmodell, um relevante Fahrzeugklassen (TRUCK_CLASSES) 
im Bild zu erkennen. 

Für jede erkannte Truck-Klasse wird die von YOLO erzeugte Maske auf die Originalbildgröße skaliert und anschließend geprüft, 
ob die segmentierte Fahrzeugfläche eine definierte Linie überschreitet. 

Das Ergebnisbild mit eingezeichneten Segmentierungen wird gespeichert, und am Ende gibt das Skript einen Boolean zurück, ob 
das Fahrzeug die Linie einhält. 
"""

if __name__ == "__main__":
    try:
        if not os.path.exists(sys.argv[1]):
            raise FileNotFoundError("Bildpfad wurde nicht gefunden")
        
        image_bgr = cv2.imread(sys.argv[1])
        output_path = os.path.join(os.path.dirname(__file__), "output", os.path.basename(sys.argv[1]).split('.')[0] + "_mask.jpg")

        if not os.path.exists(CALIB_FILE):
            raise FileNotFoundError("Datei wurde nicht gefunden") #todo if json file empty
        
        with open(CALIB_FILE, "r") as f:
            data = json.load(f)

        p1, p2 = data["scale"]

        yolo = YOLO("yolov8l-seg.pt")  # automatischer download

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

            if line_res and line_res["any_below"]:
                response_bool = False

            if not detections:
                raise RuntimeError('keine Objekte erkannt')
            else:
                result_img = draw_results(image_bgr, detections, p1, p2)
                cv2.imwrite(output_path, result_img)
                print(json.dumps({"result": response_bool}))
    except RuntimeError as e:
        print(json.dumps({"error": str(e)}))
    except FileNotFoundError as e:
        print(json.dumps({"error": str(e)}))