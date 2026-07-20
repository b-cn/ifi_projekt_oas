# Image Segmentation - Container

## Übersicht
Dieser Branch kann statt über die manuelle Installation aller Abhängigkeiten (siehe README.md in Branch segmentation/) auch vollständig über Docker gestartet werden.

In diesem Branch befindet sich das Modell mit Image Segmentation. Für die Segmentierung wird ```yolov8l-seg``` verwendet. Die Implementierung teilt sich auf in C++ für die Positionsprüfung und Python für die Ausführung der Segmentierung.

Das System ermöglicht es, interaktiv eine Referenzlinie (Waage) auf einem Bild einzuzeichnen. Die Koordinaten dieser Linie werden persistent in einer JSON-Datei gespeichert. Die Linie wird genutzt, um die erzeugten Pixel-Masken der erkannten Objekte relativ zur Waage präzise auszuwerten.

## Funktionen
* **Linien-Kalibrierung mit ```scale.cpp```**
  * Ermöglicht das manuelle Setzen von 2 Punkten mithilfe von OpenCV, um die Waagen-Referenzlinie zu definieren.
  * Berechnet anhand der Punkte automatisch die Steigung der Geraden, um die Linie über die gesamte Bildbreite zu zeichnen.
  * Speichert die Koordinaten der Punkte in der Datei ```scale_line.json```.
* **Bildegmentierung & -auswertung mit ```segment.py```**
  * Pixelgenaue Erkennung und Maskierung von Objekten.
  * Liest die Referenzlinie aus ```scale_line.json``` aus und wertet die Position der Segmentierungsmasken relativ zu dieser Linie mithilfe der importierten Library aus via ```mask_utils.py```
* **Hybrid-Umsetzung (Python / C++) mit ctypes**
  * Nutzt Python für die einfache Implementierung der Inferenz
  * Setzt für die Positionsprüfung die C++-Library ```libmask_utils``` ein (Source-Code in ```check_mask.cpp```)

## Voraussetzungen
Folgende Tools müssen installiert sein:

- Docker (mit docker compose)
- Eine bereits kalibrierte Referenzlinie im Verzeichnis `segmentation/scale_data`, s. [Referenzlinie einzeichnen](#referenzlinie-einzeichnen-auf-dem-host). Diese Datei wird nicht im Container erzeugt, sondern von außen eingebunden.
  - `OpenCV` muss hierfür installiert sein. 
  - Auf Windows muss die entsprechende OpenCV dll-Library verfügbar gemacht werden, [siehe Anleitungen](https://docs.opencv.org/4.13.0/d3/d52/tutorial_windows_install.html).


## Referenzlinie einzeichnen (auf dem Host!)

Das Kalibrierungstool `scale` öffnet ein OpenCV-Fenster und benötigt Mausinteraktion. Es muss daher vorab lokal ausgeführt werden:

```bash
cd segmentation/scale_data
./scale(.exe) <Bildpfad>
```

Dabei wird `scale_line.json` im Verzeichnis `segmentation/scale_data/` erzeugt bzw. aktualisiert. Diese Datei wird beim Start der Container den api-Container eingebunden und muss daher vor dem ersten docker compose up vorhanden sein.

## Container bauen und starten

Im Root-Verzeichnis des Branches (wo docker-compose.yml liegt):

```bash
docker compose up --build
```

Es werden zwei Container gebaut:
- api: API + Python-Segmentierung + kompilierte libmask_utils.so
- frontend: Node.js-Server + Frontend

Der erste Build dauert aufgrund von PyTorch, OpenCV und dem YOLOv8-Modell-Download mehrere Minuten.<br>
Da die Biblithek `libmask_utils.so` kompiliert werden muss und dafür `libopencv-dev` (ca. 1 GB) nötig ist, findet ein mehrstufiger Build statt. In das finale Image wird nur die fertige .so-Datei kopiert, ohne `libopencv-dev` beizubehalten.

Nach erfolgreichem Start:

Frontend: http://localhost:3000<br>
API: http://localhost:5129 ("API läuft" auf GET /)

Die segmentierten Bilder werden im Host-Verzeichnis `output` gespeichert.

Zum Stoppen:
```bash
docker compose down
```