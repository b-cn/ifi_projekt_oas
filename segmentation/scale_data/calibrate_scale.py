import sys
import cv2
import json

CALIB_FILE = "scale_line.json"

scale_points = []

def mouse_callback(event, x, y, flags, param):
    global scale_points
    if event == cv2.EVENT_LBUTTONDOWN and len(scale_points) < 2:
        scale_points.append((x, y))

def line_y_at_x(x, p1, p2):
    x1, y1 = p1
    x2, y2 = p2
    slope = (y2 - y1) / (x2 - x1)
    return y1 + slope * (x - x1)

def resize_image(image):
    h,w = image.shape[:2]
    if h != 480 and w != 640:
        image = cv2.resize(image, (640, 480))
    return image

def draw_line(image, p1, p2, color=(0, 0, 255), thickness=2):
    h, w = image.shape[:2]
    x_start, x_end = 0, w
    y_start = int(line_y_at_x(x_start, p1, p2))
    y_end = int(line_y_at_x(x_end, p1, p2))
    cv2.line(image, (x_start, y_start), (x_end, y_end), color, thickness)
    return image

def calibrate_line(image_path):
    global scale_points
    scale_points = []
    img = cv2.imread(image_path)
    if img is None:
        print(f"Bild nicht gefunden: {image_path}")
        return None

    clone = img.copy()
    cv2.namedWindow("Kalibrierung")
    cv2.setMouseCallback("Kalibrierung", mouse_callback)

    while True:
        display = clone.copy()

        for i, pt in enumerate(scale_points):
            cv2.circle(display, pt, 6, (0, 255, 255), -1)

        if len(scale_points) == 2:
            display = draw_line(display, scale_points[0], scale_points[1])

        cv2.putText(display, "Tasten: 's' Speichern, 'r' Reset, 'q' Quit", (10, 440), cv2.FONT_HERSHEY_SIMPLEX, 0.75, (255, 255, 0), 2)
        cv2.imshow("Kalibrierung", display)
        key = cv2.waitKey(20) & 0xFF

        if key == ord("s") and len(scale_points) == 2:
            data = {"scale": scale_points}
            with open(CALIB_FILE, "w") as f:
                json.dump(data, f, indent=2)
            print(f"Punkte: {scale_points}")
            cv2.destroyAllWindows()

        # reset
        elif key == ord("r"):
            scale_points = []
        # quit
        elif key == ord("q"):
            cv2.destroyAllWindows()
            return None


if __name__ == "__main__":
    calibrate_line(sys.argv[1])
