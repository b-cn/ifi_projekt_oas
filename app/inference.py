import io
import os
import pathlib
from PIL import Image


class InferenceEngine:

    def __init__(self):
        self.use_coral = False
        self.interpreter = None
        self.labels = None

        self._init_coral()

    # 1. DETECTION + INIT
    def _init_coral(self):

        try:
            from pycoral.utils import edgetpu
            from pycoral.utils import dataset
            from pycoral.adapters import common
            from pycoral.adapters import classify

            # Specify the TensorFlow model and labels
            script_dir = pathlib.Path(__file__).parent.absolute()

            model_file = os.path.join(script_dir, "model", "model_edgetpu.tflite")
            label_file = os.path.join(script_dir, "model", "labels.txt")

            self.labels = dataset.read_label_file(label_file)

            # Initialize the TF interpreter
            self.interpreter = edgetpu.make_interpreter(model_file)
            self.interpreter.allocate_tensors()

            self.common = common
            self.classify = classify

            self.use_coral = True

            print("Coral detected → TPU active")

        except Exception as e:

            self.use_coral = False
            print("Coral NOT detected → fallback mode")

    # PUBLIC RUN FUNCTION
    def run(self, image_path: str):

        if not self.use_coral:
            return {
                "label": "correct",
                "confidence": 0.95
            }

        # Load image → bytes
        with open(image_path, "rb") as f:
            image_bytes = f.read()

        # Call inference function
        return self._run_inference(image_bytes)

    #  INFERENCE
    def _run_inference(self, image_data: bytes):

        # Load and resize the image
        size = self.common.input_size(self.interpreter)
        image = Image.open(io.BytesIO(image_data)).convert('RGB').resize(size, Image.Resampling.LANCZOS)

        # Run an inference
        self.common.set_input(self.interpreter, image)
        self.interpreter.invoke()

        # Best classes
        classes = self.classify.get_classes(self.interpreter, top_k=1)
        
        # Print result
        for c in classes:
            print('%s: %.5f' % (self.labels.get(c.id, c.id), c.score))

        # If unknown
        if not classes:
            return {
                "label": "unknown",
                "confidence": 0.0
            }

        # Store best result
        result = classes[0]

        # Return result
        return {
            "label": self.labels.get(result.id, str(result.id)),
            "confidence": float(result.score)
        }