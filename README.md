# Object Detection

## Übersicht

In diesem Branch befindet sich das Modell mit Object Detection. Für die Objekterkennung wird ein eigens trainiertes ```YOLOv8n```-Modell verwendet, das mit ```ONNX Runtime``` ausgeführt wird (`/detection/best.onnx`). Die Implementierung basiert auf einem [Open-Source-Projekt](https://github.com/K4HVH/YOLOv8-ONNXRuntime-CPP) und wurde für die Anforderungen unseres Projekts angepasst.

Das System ermöglicht es dem Benutzer, interaktiv eine Waage (Erkennungsbereich) auf einem Bild einzuzeichnen. Diese Koordinaten werden persistent in einer JSON-Datei gespeichert und anschließend von der Erkennungs-Engine ausgelesen. Bei der darauffolgenden Objekterkennung wird die Position des Fahrzeugs mit diesem definierten Zielbereich abgeglichen, um zu prüfen, ob das Fahrzeug korrekt auf der Waage positioniert ist.

## Funktionen
* **Interaktive Kalibrierung mit ```draw_scale.cpp```**
  * Ermöglicht das interaktive Setzen von 4 Eckpunkten über eine GUI mithilfe von **OpenCV**, um den Bereich der Waage festzulegen.
  * Speichert die ausgewählten Eckpunkte im der Datei ```data.json```.
* **Inferenz / Modellausführung in ```engine.cpp```**
  * Objekterkennung mithilfe eines performanten ```YOLOv8n-Modells```.
  * Ermöglicht eine schnelle und hardwarebeschleunigte Inferenz (CPU/CUDA) des Modells durch die optimierte Laufzeitumgebung der ```ONNX Runtime```.
* **Positionsprüfung in ```main.cpp```**
  * Liest die Waagen-Koordinaten aus ```data.json``` aus und vergleicht sie mit der erkannten Fahrzeug-Bounding-Box.
  * Gibt das Prüfergebnis als JSON-Response aus und speichert ein annotiertes Ergebnisbild unter ```outputs/```.

## Voraussetzungen 
Folgende Tools müssen installiert sein:

- .NET 10 SDK
- Node.js (mind. Version 24)
- C++17

- OpenCV (mind. Version 4)
- [ONNX Runtime](https://www.nuget.org/packages/Microsoft.ML.OnnxRuntime) (Version 1.26.0)
- [nlohmann-json](https://github.com/nlohmann/json) (Version 3.12.0)

## Programm starten

Vor Ausführung müssen die ausführbaren Dateien `/detection/detect` und `/detection/draw_scale/scale` vorhanden sein. 

### Waage einzeichnen
```scale``` ausführen

```bash
./detection/scale(.exe) ../detection/BeispielBild.jpg
```

#### API starten
```bash
cd Api && dotnet run
```

#### Frontend starten
```bash
cd frontend && node server.js
```

Nach erfolgreichem Start:

Frontend: http://localhost:3000<br>
API: http://localhost:5129 (liefert API läuft auf GET /)

Die Bilder mit eingezeichneten Bounding Boxes werden im Verzeichnis `outputs` gespeichert.

## Quelle
Dieses Projekt nutzt Code und Konzepte aus folgendem Open-Source-Repository, lizenziert unter Apache 2.0:

* **[YOLOv8 ONNX Runtime C++ Implementation](https://github.com/K4HVH/YOLOv8-ONNXRuntime-CPP)**
  * Entwickelt von [K4HVH](https://github.com/K4HVH/)
  * Diente als fundamentale Basis für die Integration der ONNX Runtime.