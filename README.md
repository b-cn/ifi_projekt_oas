# Object Detection

## Übersicht

In dieser Branch "```detection```" ist das Object Detection Modell unseres Projekts. Für die Objekterkennung verwenden wir das ```YOLOv8n```-Modell, das mit der ```ONNX Runtime``` ausgeführt wird. Die Implementierung basiert auf einem [Open-Source-Projekt](https://github.com/K4HVH/YOLOv8-ONNXRuntime-CPP) und wurde für die Anforderungen unseres Projekts angepasst.

Das System ermöglicht es dem Benutzer, interaktiv eine **Waage** (Erkennungsbereich) auf einem Bild einzuzeichnen. Diese Koordinaten werden persistent in einer **JSON-Datei** gespeichert und anschließend von der Erkennungs-Engine ausgelesen. Bei der darauffolgenden Objekterkennung wird die Position des Fahrzeugs mit diesem definierten Zielbereich abgeglichen, um zu prüfen, ob das Fahrzeug korrekt auf der Waage positioniert ist.

## Funktionen
* **Interaktive Kalibrierung: ```draw_scale```**
  * **Punkteauswahl:** Ermöglicht das interaktive Setzen von 4 Eckpunkten über eine GUI mithilfens **OpenCV**, um den Bereich der Waage festzulegen.
  * **Persistenz:** Speichert die ausgewählten Eckpunkte dauerhaft im JSON-Format (```data.json```).
* **Inferenz / Modellausführung (```engine```)**
  * **Modell-Basis:** Objekterkennung mithilfe eines performanten ```YOLOv8n-Modells```.
  * **ONNX Runtime:** Ermöglicht eine schnelle und hardwarebeschleunigte Inferenz (CPU/CUDA) des Modells.
* **Positionsprüfung in ```main```**
  * **Datenabgleich:** Liest die Waagen-Koordinaten aus der ```data.json``` aus und vergleicht sie mit der erkannten Fahrzeug-Bounding-Box.
  * **Feedback & Export:** Gibt das Prüfergebnis als JSON-Response aus und speichert ein annotiertes Ergebnisbild unter ```outputs/```.


## Voraussetzungen 
Für dieses Projekt werden folgende Komponenten benötigt:

- [ONNX Runtime](https://www.nuget.org/packages/Microsoft.ML.OnnxRuntime) (Version 1.26.0)
- [OpenCV](https://docs.opencv.org/4.0.0/index.html) (mind. Version 4)
- [nlohmann](https://github.com/nlohmann/json) (Version 3.12.0)
- [Microsoft Visual C++ (MSVC)](https://code.visualstudio.com/docs/cpp/config-msvc)
- [.NET 10 SDK](https://dotnet.microsoft.com/en-us/download/dotnet/10.0) (für die API)
- [Node.js](https://nodejs.org/en/download) (mind. Version 24 für das Frontend)
- Bilder aus einer festen Vogelperspektive

## Programm starten

### Waage einzeichnen

1. Über das Terminal zu ```draw_scale``` navigieren

```bash
cd .\detection\draw_scale\
```

2. ```draw_scale``` ausführen
```bash
.\draw_scale.exe ..\BeispielBild.jpg
```

### Api starten
1. Über das Terminal zum ```api```-Verzeichnis navigieren

```bash
cd .\api\
```
2. Api starten
```bash
dotnet run
```

### Frontend starten
1. Über das Terminal zum ```frontend```-Verzeichnis navigieren

```bash
cd .\frontend\
```
2. ```node.js``` starten
```bash
node server.js
```
Folgendes sollte angezeigt werden:
```bash
Server läuft auf http://localhost:3000
```

## Credits
Dieses Projekt nutzt Code und Konzepte aus folgendem Open-Source-Repository:

* **YOLOv8 ONNX Runtime C++ Implementation**
  * Entwickelt von [K4HVH](https://github.com/K4HVH/YOLOv8-ONNXRuntime-CPP)
  * Diente als fundamentale Basis für die Integration der ONNX Runtime in unserem C++ Projekt.