# Image Classification

## Übersicht

In dieser Branch ```classification``` befindet sich das Image-Classification-Modell unseres Projekts. Für die Bildklassifikation verwenden wir ein TensorFlow-Lite-Modell, das für die Ausführung auf dem Google Coral USB Accelerator kompiliert wurde. Bei dem Modell handelt es sich um das ```Bildklassifikationsmodell von Teachable Machine```.

Das System prüft anhand eines hochgeladenen Bildes, ob der LKW korrekt positioniert ist. Dabei wird die Inferenz auf dem hochgeladenen Bild ausgeführt und das Bild einer der Klassen ```correct``` (der LKW steht korrekt auf der Waage) oder ```incorrect``` (der LKW steht nicht korrekt auf der Waage) zugeordnet. Diese Information wird anschließend an den Benutzer weitergegeben.
Wenn kein Coral USB Accelerator verfügbar ist oder die Initialisierung fehlschlägt, wird ein Dummy-Ergebnis zurückgegeben.

## Funktionen
* **Inferenz / Modellausführung in ```inference.py```**
  * Bildklassifizierung mithilfe eines mit Teachable Machine trainierten Bildklassifikationsmodells.
  * Die möglichen Klassen werden aus der Datei ```model/labels.txt``` geladen.
  * Der ```Coral USB Accelerator``` ermöglicht eine schnelle und hardwarebeschleunigte Inferenz des Modells.
* **Positionsprüfung in ```predict.py```**
  * Prüft, ob das erkannte Label aus ```inference.py``` ```correct``` ist.
  * Gibt das Prüfergebnis als JSON-Response aus.
* **Modelltraining in `training/KIBildanalyse.ipynb`**
  * Training und Evaluation des Image-Classification-Modells mit MobileNetV2 in Google Colab.

## Voraussetzungen 
Folgende Tools müssen installiert sein:

- [Python](https://www.python.org/downloads/) (Version 3.6 - 3.9)
- [Edge TPU runtime](https://gweb-coral-full.uc.r.appspot.com/docs/accelerator/get-started#1-install-the-edge-tpu-runtime)
- [PyCoral](https://gweb-coral-full.uc.r.appspot.com/docs/accelerator/get-started#2-install-the-pycoral-library)
- [NumPy](https://numpy.org/install/) (Version < 2)
- [Pillow](https://pypi.org/project/Pillow/) (mind. Version 9.1.0)
- [.NET 10 SDK](https://dotnet.microsoft.com/en-us/download/dotnet/10.0)
- [Node.js](https://nodejs.org/en/download) (mind. Version 24)

## Programm starten

### API starten
```bash
cd Api && dotnet run
```
### Frontend starten

```bash
cd frontend && node server.js
```

Folgendes sollte angezeigt werden:
```bash
Server läuft auf http://localhost:3000
```