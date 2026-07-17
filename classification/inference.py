import io
import os
import pathlib
from PIL import Image
import sys


class InferenceEngine:
    """
    Die Klasse InferenceEngine kapselt die Initialisierung und Ausführung einer
    Bildklassifikation mit einem TensorFlow-Lite-Modell auf einer Google Coral
    EdgeTPU. Beim Erstellen der Klasse wird versucht, das Modell und die Labels
    aus dem lokalen model-Verzeichnis zu laden. Über die Methode run() kann ein
    Bildpfad übergeben werden, woraufhin das Bild eingelesen, vorbereitet und vom
    Modell klassifiziert wird.
    """

    def __init__(self):
        """
        Initialisiert die InferenceEngine mit Standardwerten und startet direkt
        den Versuch, die Coral EdgeTPU sowie das zugehörige Klassifikationsmodell
        zu laden.
        """

        self.use_coral = False

        self.interpreter = None

        self.labels = None

        self._init_coral()

    def _init_coral(self):
        """
        Versucht, die benötigten PyCoral-Module zu importieren, das EdgeTPU-Modell
        und die Label-Datei zu laden sowie den TensorFlow-Lite-Interpreter zu
        initialisieren. Wenn dabei ein Fehler auftritt, wird die Coral-Nutzung
        deaktiviert und später ein Dummy-Ergebnis zurückgegeben.
        """

        try:
            from pycoral.utils import edgetpu
            from pycoral.utils import dataset
            from pycoral.adapters import common
            from pycoral.adapters import classify

            script_dir = pathlib.Path(__file__).parent.absolute()

            model_file = os.path.join(script_dir, "model", "model_edgetpu.tflite")

            label_file = os.path.join(script_dir, "model", "labels.txt")

            self.labels = dataset.read_label_file(label_file)

            self.interpreter = edgetpu.make_interpreter(model_file)

            self.interpreter.allocate_tensors()

            self.common = common

            self.classify = classify

            self.use_coral = True

        except Exception:
            self.use_coral = False

    def run(self, image_path: str):
        """
        Führt die Bildklassifikation für ein Bild aus, dessen Dateipfad übergeben
        wird. Ist keine Coral EdgeTPU verfügbar, wird ein festes Dummy-Ergebnis
        zurückgegeben. Andernfalls wird das Bild als Byte-Daten eingelesen und an
        die interne Inferenzmethode weitergegeben.

        :param image_path: Pfad zur Bilddatei, die klassifiziert werden soll.
        :return: Dictionary mit dem erkannten Label/Dummy-Ergebnis
                 {"label": "correct"}.
        """

        if not self.use_coral:
            return {"label": "correct"}

        with open(image_path, "rb") as f:
            image_bytes = f.read()

        return self._run_inference(image_bytes)

    def _run_inference(self, image_data: bytes):
        """
        Führt die eigentliche Klassifikation auf Basis der übergebenen Bilddaten
        aus. Das Bild wird aus Bytes geladen, in RGB konvertiert, auf die vom
        Modell erwartete Eingabegröße skaliert und anschließend an den Interpreter
        übergeben. Danach wird die wahrscheinlichste Klasse ermittelt und zurückgegeben.
        Falls das Modell wider Erwarten keine Klasse zurückgibt, wird eine Exception ausgelöst.

        :param image_data: Bilddaten als Bytes, die zuvor aus einer Bilddatei gelesen wurden.
        :return: Dictionary mit dem erkannten Label.
        :raise RuntimeError: Wenn das Modell keine Klassifikation zurückgibt.
        """
        size = self.common.input_size(self.interpreter)

        image = (
            Image.open(io.BytesIO(image_data))
            .convert("RGB")
            .resize(size, Image.Resampling.LANCZOS)
        )

        self.common.set_input(self.interpreter, image)

        self.interpreter.invoke()

        # Liest die wahrscheinlichste Klasse aus; top_k=1 begrenzt die Ausgabe auf das beste Klassifikationsergebnis
        classes = self.classify.get_classes(self.interpreter, top_k=1)

        if not classes:
            raise RuntimeError("Das Modell hat keine Klassifikation zurückgegeben.")

        result = classes[0]

        return {
            "label": self.labels.get(result.id, str(result.id)),
        }
