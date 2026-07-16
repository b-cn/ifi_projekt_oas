"""
Der Code lädt ein Bild, segmentiert darin mit einem YOLOv8-Segmentierungsmodell Busse und LKWs,
prüft deren Masken gegen eine zuvor kalibrierte Linie und gibt anschließend ein Ergebnis zurück.
Sobald eine erkannte Fahrzeugmaske die definierte Linie unterschreitet beziehungsweise den kritischen
Bereich berührt, wird response_bool auf False gesetzt.
"""
import sys
import cv2
import numpy as np
from ultralytics import YOLO
import json
import os

try:
    from mask_utils import check_mask_vs_line
except FileNotFoundError as e:
    error_response = {"error": str(e)}
    print(json.dumps(error_response), file=sys.stderr)
    sys.exit(1)
    
except Exception as e:
    error_response = {"error": f"mask_utils Importierung fehlgeschlagen: {str(e)}"}
    print(json.dumps(error_response), file=sys.stderr)
    sys.exit(1)

# Pfad zur Kalibrierdatei, in der die Referenzlinie gespeichert ist.
CALIB_FILE = os.path.join(os.path.dirname(__file__), "scale_data/scale_line.json")

# COCO Datensatz Klassenliste aus coco.yaml, bei dem nur LKW("truck") und Busse("bus") berücksichtigt werden
TRUCK_CLASSES = {7: "truck", 5: "bus"}

# Mindest-Konfidenz für YOLO-Erkennungen: Objekte mit geringerer Konfidenz als 0.3 werden ignoriert.
CONF_THRESHOLD = 0.3

# ─────────────────────────────────────────────────────────────

response_bool = True

def line_y_at_x(x, p1, p2):
    """
    line_y_at_x(x, p1, p2):
    Berechnet den y-Wert einer Geraden an der Position x.

    Parameter:
    :param int x: x-Koordinate, für die der y-Wert berechnet werden soll.
    :param int p1: erster Punkt der Linie als Tupel oder Liste, z. B. (x1, y1).
    :param int p2: zweiter Punkt der Linie als Tupel oder Liste, z. B. (x2, y2).
    :return: int, Ergebnis der Geradengleichung
    """
    x1, y1 = p1
    x2, y2 = p2
    slope = (y2 - y1) / (x2 - x1)
    return y1 + slope * (x - x1)

def draw_line(image, p1, p2, color=(0, 0, 255), thickness=2):
    """
    draw_line(image, p1, p2, color=(0, 0, 255), thickness=2):
    Zeichnet die durch p1 und p2 definierte Linie über die gesamte Bildbreite.

    Parameter:
    image: Eingabebild im BGR-Format.
    p1: erster Punkt der Linie, z. B. (x1, y1).
    p2: zweiter Punkt der Linie, z. B. (x2, y2).
    color: Linienfarbe im BGR-Format, standardmäßig Rot.
    thickness: Linienstärke in Pixeln.
    """
    h, w = image.shape[:2]
    x_start, x_end = 0, w
    y_start = int(line_y_at_x(x_start, p1, p2))
    y_end   = int(line_y_at_x(x_end,   p1, p2))
    cv2.line(image, (x_start, y_start), (x_end, y_end), color, thickness)
    return image

def draw_results(image_bgr, detections, p1, p2):

    """
    draw_results(image_bgr, detections, p1, p2):
    Zeichnet die Segmentierungsergebnisse und die Referenzlinie in das Bild.

    Parameter:
    image_bgr: Originalbild im BGR-Format.
    detections: Liste erkannter Objekte inklusive Maske, Label, Konfidenz und Linienprüfung.
    p1: erster Punkt der Referenzlinie.
    p2: zweiter Punkt der Referenzlinie.
    """

    overlay = image_bgr.copy()

    for det in detections:
        mask = det["mask"]
        line_res = det["line_res"]

        crossing = line_res and line_res["any_below"]
        mask_color = (0, 0, 200) if crossing else (0, 200, 0)

        colored = np.zeros_like(image_bgr)
        colored[mask] = mask_color
        overlay = cv2.addWeighted(overlay, 1.0, colored, 0.45, 0)

        # Optional könnte hier zusätzlich eine Bounding Box gezeichnet werden.
        # x1, y1, x2, y2 = det["bbox"]
        # cv2.rectangle(overlay, (x1, y1), (x2, y2), mask_color, 2)

    draw_line(overlay, p1, p2)
    return overlay

def main():
    # sys.argv[1] enthält den Bildpfad, der beim Skriptaufruf übergeben wird.
    if len(sys.argv) < 2:
        raise ValueError("kein Bildpfad gegeben")
    
    if not os.path.exists(sys.argv[1]):
        raise FileNotFoundError(f"Bild wurde nicht gefunden: {sys.argv[1]}")

   
    image_bgr = cv2.imread(sys.argv[1])
    if image_bgr is None:
        raise ValueError(f"Bild wurde nicht geladen: {sys.argv[1]}")

    
    output_dir = os.path.join(os.path.dirname(__file__), "output")
    os.makedirs(output_dir, exist_ok=True)
    output_path = os.path.join(output_dir, os.path.basename(sys.argv[1]).split('.')[0] + "_mask.jpg")

    
    if not os.path.exists(CALIB_FILE):
        raise FileNotFoundError(f"Calibration Datei wurde nicht gefunden: {CALIB_FILE}")
    
    if os.path.getsize(CALIB_FILE) < 3:
        raise RuntimeError("JSON Datei ist leer")

    with open(CALIB_FILE, "r") as f:
        data = json.load(f)

    p1, p2 = data["scale"]

    # Automatischer download von YOLOv8-seg.
    yolo = YOLO("yolov8l-seg.pt")

   
    results = yolo(image_bgr, conf=CONF_THRESHOLD, verbose=False)[0]

    detections = []
    response_bool = True
    
    for i, box_name in enumerate(results.boxes):
        cls_id = int(box_name.cls[0])
        if cls_id not in TRUCK_CLASSES:
            continue

        mask_raw = results.masks.data[i].cpu().numpy()  # float32, 0.0/1.0
        mask = mask_raw.astype(bool)

        # Maske an Bildgröße anpassen – YOLO gibt verkleinerte Masken zurück.
        h, w = image_bgr.shape[:2]
        mask = cv2.resize(
            mask.astype(np.uint8), (w, h), interpolation=cv2.INTER_NEAREST
        ).astype(bool)


        # Optional könnten die Koordinaten der Bounding Box extrahiert werden.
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
        raise RuntimeError("Keine LKW Fahrzeuge wurden erkannt")
    
    
    result_img = draw_results(image_bgr, detections, p1, p2)
    cv2.imwrite(output_path, result_img)
    
    return {"result": response_bool, "output_path": output_path}


# ── Main ─────────────────────────────────────────────────────
if __name__ == "__main__":
    try:
        result = main()
        print(json.dumps({"result": result["result"]}))        
    except (FileNotFoundError, json.JSONDecodeError, ValueError, RuntimeError) as e:
        error_response = {"error": str(e)}
        print(json.dumps(error_response), file=sys.stderr)
        sys.exit(1)

    except Exception as e: 
        error_response = {"error": f"Unexpected {str(e)}"}
        print(json.dumps(error_response), file=sys.stderr)
        sys.exit(1)

