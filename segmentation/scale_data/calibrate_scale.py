"""
Das calibrate_scale.py Skript dient zur interaktiven Kalibrierung einer Referenzlinie für ein
Bildanalyse- oder Segmentierungsprojekt. Ein Bild wird mit OpenCV geöffnet, der
Benutzer setzt per Mausklick zwei Punkte, und aus diesen Punkten wird eine Linie
berechnet und im Bild angezeigt. Die Koordinaten der beiden Punkte werden beim
Speichern in der JSON-Datei scale_line.json abgelegt, damit sie später für die
Auswertung von Segmentierungsmasken relativ zu dieser Linie genutzt werden können.
"""

import sys
import cv2
import json

CALIB_FILE = "scale_line.json"

# Globale Liste zur Speicherung der zwei vom Benutzer gesetzten Linienpunkte.
scale_points = []

def mouse_callback(event, x, y, flags, param):

    """
    def mouse_callback(event, x, y, flags, param):
    Callback-Funktion für Mausereignisse im OpenCV-Fenster.

    Diese Funktion wird automatisch von OpenCV aufgerufen, wenn im Fenster
    "Kalibrierung" ein Mausereignis auftritt. Bei einem linken Mausklick wird
    die aktuelle Mausposition als Punkt gespeichert. Es werden maximal zwei
    Punkte aufgenommen, da diese den Anfangs- und Endpunkt der Referenzlinie
    definieren. Die Funktion gibt keine Rückgabe wieder, sondern verändert 
    die Liste scale_points.

    Parameter:
    event: Art des Mausereignisses, bspw. cv2.EVENT_LBUTTONDOWN für einen linken Mausklick.
    x: x-Koordinate der Mausposition im Bild.
    y: y-Koordinate der Mausposition im Bild.
    """

    global scale_points
    if event == cv2.EVENT_LBUTTONDOWN and len(scale_points) < 2:
        scale_points.append((x, y))

def line_y_at_x(x, p1, p2):

    """
    def line_y_at_x(x, p1, p2):
    Berechnet den y-Wert einer Geraden an einer bestimmten x-Position.

    Die Funktion verwendet zwei Punkte p1 und p2, um daraus die Steigung einer
    Geraden zu berechnen. Anschließend wird für die übergebene x-Koordinate der
    passende y-Wert auf dieser Geraden berechnet. Dies wird benötigt, um die
    Referenzlinie über die gesamte Bildbreite zeichnen zu können.

    Parameter:
    x: x-Koordinate, für die der zugehörige y-Wert auf der Linie berechnet werden soll.
    p1: erster Punkt der Linie als Tupel oder Liste im Format (x, y).
    p2: zweiter Punkt der Linie als Tupel oder Liste im Format (x, y).

    Rückgabe:
    y-Wert der Linie an der Position x als numerischer Wert.
    """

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

    """
    def calibrate_line(image_path):
    Startet die interaktive Kalibrierung einer Referenzlinie in einem Bild.

    Die Funktion lädt ein Bild vom angegebenen Pfad, skaliert es auf eine feste
    Größe und zeigt es in einem OpenCV-Fenster an. Der Benutzer kann zwei
    Punkte per Mausklick setzen. Sobald zwei Punkte gesetzt wurden, wird daraus
    eine Linie berechnet und im Bild dargestellt. Mit der Taste 's' werden die
    Punkte in der Datei scale_line.json gespeichert, mit 'r' wird die Auswahl
    zurückgesetzt und mit 'q' wird die Kalibrierung beendet.

    Parameter:
    image_path: Pfad zum Bild, in dem die Referenzlinie gesetzt werden soll.

    """

    global scale_points
    scale_points = []
    img = cv2.imread(image_path)

    # Falls das Bild nicht geladen werden konnte, wird die Funktion beendet.
    if img is None:
        print(f"Bild nicht gefunden: {image_path}")
        return None

    clone = img.copy()

    # OpenCV-Fenster erstellen und Mauscallback registrieren.
    cv2.namedWindow("Kalibrierung")
    cv2.setMouseCallback("Kalibrierung", mouse_callback)

    while True:
        # In jeder Schleife wird eine neue Kopie erzeugt, damit Punkte neu eingezeichnet werden.
        display = clone.copy()

        # Bereits gesetzte Punkte im Bild gelb markieren.
        for i, pt in enumerate(scale_points):
            cv2.circle(display, pt, 6, (0, 255, 255), -1)

        # Wenn zwei Punkte vorhanden sind Referenzlinie einzeichnen.
        if len(scale_points) == 2:
            display = draw_line(display, scale_points[0], scale_points[1])

        cv2.putText(display, "Tasten: 's' Speichern, 'r' Reset, 'q' Quit", (10, 440), cv2.FONT_HERSHEY_SIMPLEX, 0.75, (255, 255, 0), 2)
        cv2.imshow("Kalibrierung", display)
        key = cv2.waitKey(20) & 0xFF

        if key == ord("s") and len(scale_points) == 2:
            # Punkte in einem Dictionary speichern, damit sie als JSON abgelegt werden können.
            data = {"scale": scale_points}

            # JSON-Datei schreiben, damit die Kalibrierung später wiederverwendet werden kann.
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
