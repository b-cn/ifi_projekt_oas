# Projekt: Industrieller Bildanalyseprozess mittels KI-Edge-Hardware

## Übersicht

Dieses Repository beinhaltet verschiedene Prototypen, die zur Prüfung folgender Fragestellung erstellt wurden: 

> Wie kann die Positionskontrolle von LKW auf Waagenspuren mittels einer KI-gestützten Bildanalyse erfolgen?

Um die optimale technologische Lösung zu finden, wurden drei unterschiedliche Ansätze in separaten Branches implementiert.


## Einblick in die Branches

### 1. Image Classification (`branch: classification`)
Bei diesem Ansatz wird mit `Teachable Machine` trainiertes Modell direkt klassifiziert, ob der LKW korrekt steht oder nicht.
* **Funktionsweise:** Das Bild wird geladen und per Inferenz einer von zwei Klassen zugeordnet: `correct` oder `incorrect`. 
* **Besonderheit:** Hardware-Beschleunigung via Google Coral USB Accelerator.

### 2. Object Detection (`branch: detection`)
Hier wird das Fahrzeug als Objekt erkannt und dessen Position mit festen Waagen-Koordinaten verglichen.
* **Funktionsweise:** Über eine OpenCV-Oberfläche (`draw_scale.cpp`) zeichnet der User einmalig die 4 Eckpunkte der Waage ein. Das `YOLOv8n`-Modell erkennt den LKW als Bounding-Box und gleicht ab, ob sich das Fahrzeug innerhalb des definierten Zielbereichs befindet.
* **Besonderheit:** Komplett in C++ mit der *ONNX Runtime* umgesetzt.

### 3. Image Segmentation (`branch: segmentation`)
Bei diesem Ansatz wird der LKW segmentiert und mit festen Waagen-Koordinaten pixelgenau verglichen.
* **Funktionsweise:** Der Nutzer definiert per OpenCV eine Referenzlinie für die Waage. Das `YOLOv8l-seg`-Modell erzeugt eine exakte Pixelmaske des LKW. Eine C++-Bibliothek wertet anschließend aus, wie die Maske relativ zur Linie liegt.
* **Besonderheit:** Ein Hybrid-Projekt. Die einfache KI-Inferenz läuft in Python, während die mathematische Auswertung der Pixelmasken in C++ (`check_mask.cpp`) via `ctypes` ausgelagert ist.

### 4. Image Segmentation containierisiert (`branch: segmentation-container`)
Ermöglicht Build des Branches segmentation als Docker Container.

### 5. Image Segmentation containierisiert (`branch: dev-main-2`)
Entwurf einer 2-Bilder-Analyse.

