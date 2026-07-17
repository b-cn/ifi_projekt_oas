# Image Segmentation

## Übersicht
In dieser Branch "```segmentation```" befindet sich das Modell mit Image Segmentation. Für die Segmentierung wird ```yolov8l-seg```. Die Implementierung teilt sich auf in C++ für die Positionsprüfung und Python für die Ausführung der Segmentierung.

Das System ermöglicht es, interaktiv eine **Referenzlinie** (Waage) auf einem Bild einzuzeichnen. Die Koordinaten dieser Linie werden persistent in einer **JSON-Datei** gespeichert. Die Linie wird genutzt, um die erzeugten Pixel-Masken der erkannten Objekte relativ zur Waage präzise auszuwerten.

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

- numpy, ultralytics, matplotlib, torch, torchvision
- OpenCV (mind. Version 4)
- .NET 10 SDK
- Node.js (mind. Version 24)

## Programm starten

#### Referenzlinie einzeichnen

1. In das Verzeichnis ```scale_data``` navigieren

```bash
cd segmentation/scale_data
```

2. ```scale``` ausführen
```bash
./scale(.exe) ../BeispielBild.jpg
```

#### API starten
```bash
cd Api && dotnet run
```

#### Frontend starten
```bash
cd frontend && node server.js
```
Folgendes sollte angezeigt werden:
```bash
Server läuft auf http://localhost:3000
```