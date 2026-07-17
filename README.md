# Object Detection

## Übersicht

In diesem Branch befindet sich Modell mit Object Detection. Für die Objekterkennung wird das ```YOLOv8n```-Modell verwendet, das mit der ```ONNX Runtime``` ausgeführt wird. Die Implementierung basiert auf einem [Open-Source-Projekt](https://github.com/K4HVH/YOLOv8-ONNXRuntime-CPP) und wurde für die Anforderungen unseres Projekts angepasst.

Das System ermöglicht es dem Benutzer, interaktiv eine Waage (Erkennungsbereich) auf einem Bild einzuzeichnen. Diese Koordinaten werden persistent in einer JSON-Datei gespeichert und anschließend von der Erkennungs-Engine ausgelesen. Bei der darauffolgenden Objekterkennung wird die Position des Fahrzeugs mit diesem definierten Zielbereich abgeglichen, um zu prüfen, ob das Fahrzeug korrekt auf der Waage positioniert ist.

## Funktionen
* **Interaktive Kalibrierung: ```draw_scale```**
  * Ermöglicht das interaktive Setzen von 4 Eckpunkten über eine GUI mithilfe von **OpenCV**, um den Bereich der Waage festzulegen.
  * Speichert die ausgewählten Eckpunkte im der Datei ```data.json```.
* **Inferenz / Modellausführung: ```engine```**
  * Objekterkennung mithilfe eines performanten ```YOLOv8n-Modells```.
  * Ermöglicht eine schnelle und hardwarebeschleunigte Inferenz (CPU/CUDA) des Modells.
* **Positionsprüfung in ```main```**
  * Liest die Waagen-Koordinaten aus ```data.json``` aus und vergleicht sie mit der erkannten Fahrzeug-Bounding-Box.
  * Gibt das Prüfergebnis als JSON-Response aus und speichert ein annotiertes Ergebnisbild unter ```outputs/```.


## Voraussetzungen 
Folgende Tools müssen installiert sein:

- C++17
- [ONNX Runtime](https://www.nuget.org/packages/Microsoft.ML.OnnxRuntime) (Version 1.26.0)
- OpenCV (mind. Version 4)
- [nlohmann-json](https://github.com/nlohmann/json) (Version 3.12.0)
- .NET 10 SDK
- Node.js (mind. Version 24)

## Programm starten

### Waage einzeichnen
1. In das Verzeichnis ```draw_scale``` navigieren

```bash
cd detection/draw_scale
```

2. ```draw_scale``` ausführen
```bash
./draw_scale(.exe) ../BeispielBild.jpg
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
# Image Segmentation

## Übersicht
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

- numpy, ultralytics, matplotlib, torch, torchvision
- OpenCV (mind. Version 4)
- .NET 10 SDK
- Node.js (mind. Version 24)
- Python 3.13

## Programm starten

#### Referenzpunkte einzeichnen

1. In das Verzeichnis ```draw_scale``` navigieren

```bash
cd detection/draw_scale
```

2. ```draw_scale``` ausführen
```bash
./draw_scale(.exe) ../BeispielBild.jpg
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

## Quelle
Dieses Projekt nutzt Code und Konzepte aus folgendem Open-Source-Repository, lizenziert unter Apache 2.0:

* **[YOLOv8 ONNX Runtime C++ Implementation](https://github.com/K4HVH/YOLOv8-ONNXRuntime-CPP)**
  * Entwickelt von [K4HVH](https://github.com/K4HVH/)
  * Diente als fundamentale Basis für die Integration der ONNX Runtime.