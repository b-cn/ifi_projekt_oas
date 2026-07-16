# Object Segmentation

## Übersicht
In dieser Branch "```segmentation```" ist das Object Segmentation Modell unseres Projekts. Für die Objektsegmentierung verwenden wir das ```YOLOv8-Seg-Modell```. Die Implementierung teilt sich auf in Python für die interaktive Kalibrierung und C++ für die performante Ausführung der Segmentierung.

Das System ermöglicht es, interaktiv eine **Referenzlinie** (Waage) auf einem Bild einzuzeichnen. Die Koordinaten dieser Linie werden persistent in einer **JSON-Datei** gespeichert. Das Segmentierungsmodell nutzt diese Linie anschließend, um die erzeugten Pixel-Masken der erkannten Objekte relativ zur Waage präzise auszuwerten.

## Funktionen
* **Interaktive Linien-Kalibrierung mit ```calibrate_scale.py```**
  * **Zwei-Punkt-Auswahl:** Ermöglicht das manuelle Setzen von 2 Punkten über eine GUI Mithelfens **OpenCV**, um die Waagen-Referenzlinie zu definieren.
  * **Dynamische Geradenberechnung:** Berechnet anhand der Punkte automatisch die Steigung der Geraden, um die Linie über die gesamte Bildbreite zu zeichnen.
  * **Persistente Speicherung:** Legt die Koordinaten der Punkte beim Speichern direkt in der Datei ```scale_line.json``` ab.
* **Objektsegmentierung & Auswertung (```main```)**
  * **Präzise Maskierung:** Nutzt ```YOLOv8-Seg``` zur pixelgenauen Erkennung und Maskierung von Objekten.
  * **Linien-Abgleich:** Liest die Referenzlinie aus ```scale_line.json``` aus und wertet die Position der Segmentierungsmasken relativ zu dieser Linie aus.
* **Hybrid-Inferenz (Python / C++)**
  * Entwicklungs-Flexibilität: Nutzt Python für die schnelle und visuelle Kalibrierung.
  * Inferenz-Performance: Setzt für die eigentliche Segmentierung und Pipeline-Ausführung auf schnellen C++ Code mit **OpenCV**-Anbindung.
## Vorraussetzungen
Für dieses Projekt werden folgende Komponenten benötigt:

- [NumPy](https://numpy.org/install/)
- [OpenCV](https://docs.opencv.org/4.0.0/index.html) (mind. Version 4)
- [Microsoft Visual C++ (MSVC)](https://code.visualstudio.com/docs/cpp/config-msvc)
- [.NET 10 SDK](https://dotnet.microsoft.com/en-us/download/dotnet/10.0) (für die API)
- [Node.js](https://nodejs.org/en/download) (mind. Version 24 für das Frontend)

## Programm starten

### Referenzlinie einzeichnen

1. Über den Terminal zu ```scale``` navigieren

```bash
cd .\segmentation\scale_data\
```

2. ```scale``` ausführen
```bash
.\scale.exe ..\BeispielBild.jpg
```

### Api starten
1. Über den Terminal zum ```api``` Verzeichnis navigieren

```bash
cd .\api\
```
2. Api starten
```bash
dotnet run
```

### Frontend starten
1. Über den Terminal zum ```frontend``` Verzeichnis navigieren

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