# Projekt: Industrieller Bildanalyseprozess mittels KI-Edge-Hardware

## Übersicht

Dieses Repository beinhaltet verschiedene Prototypen, die zur Prüfung folgender Fragestellung erstellt wurden: 

> Wie kann die Positionskontrolle von LKW auf Waagenspuren mittels einer KI-gestützten Bildanalyse erfolgen?

Um die optimale technologische Lösung zu finden, wurden drei unterschiedliche Ansätze in separaten Branches implementiert.


## Einblick in die Branches

### 1. Image Classification (`branch: classification`)
Bei diesem Ansatz wird mit `Teachable Machine` trainiertes Modell direkt klassifiziert, ob der LKW korrekt steht oder nicht.
* **Funktionsweise:** Das Bild wird geladen und per Inferenz einer von zwei Klassen zugeordnet: `correct` oder `incorrect`. 
* **Besonderheit:** Extrem schnell durch Hardware-Beschleunigung via Google Coral USB Accelerator. Falls keine TPU vorhanden ist, greift ein Dummy-Fallback.

### 2. Object Detection (`branch: detection`)
Hier wird das Fahrzeug als Objekt erkannt und dessen Position mit festen Waagen-Koordinaten verglichen.
* **Funktionsweise:** Über eine OpenCV-Oberfläche (`draw_scale.cpp`) zeichnet der Nutzer einmalig die 4 Eckpunkte der Waage ein. Das performante `YOLOv8n`-Modell erkennt den LKW als Bounding-Box und gleicht ab, ob sich das Fahrzeug innerhalb des definierten Zielbereichs befindet.
* **Besonderheit:** Komplett in C++ mit der *ONNX Runtime* umgesetzt für maximale Performance auf CPU/CUDA.

### 3. Image Segmentation (`branch: segmentation`)
Bei diesem Ansatz wird der LKW segmentiert und mit festen Waagen-Koordinaten pixelgenau verglichen.
* **Funktionsweise:** Der Nutzer definiert per OpenCV eine Referenzlinie für die Waage. Das `YOLOv8l-seg`-Modell erzeugt eine exakte Pixelmaske des LKW. Eine C++-Bibliothek wertet anschließend aus, wie die Maske relativ zur Linie liegt.
* **Besonderheit:** Ein Hybrid-Projekt. Die einfache KI-Inferenz läuft in Python, während die mathematische Auswertung der Pixelmasken für maximale Geschwindigkeit in C++ (`check_mask.cpp`) via `ctypes` ausgelagert ist.
