import io
import os
import pathlib
from pycoral.utils import edgetpu
from pycoral.utils import dataset
from pycoral.adapters import common
from pycoral.adapters import classify
from PIL import Image

# Specify the TensorFlow model and labels
script_dir = pathlib.Path(__file__).parent.absolute()

model_file = os.path.join(script_dir, "model", "model_edgetpu.tflite")
label_file = os.path.join(script_dir, "model", "labels.txt")

labels = dataset.read_label_file(label_file)

# Initialize the TF interpreter
interpreter = edgetpu.make_interpreter(model_file)
interpreter.allocate_tensors()

def run_inference(image_data: bytes):

  # Load and resize the image
  size = common.input_size(interpreter)
  image = Image.open(io.BytesIO(image_data)).convert('RGB').resize(size, Image.Resampling.LANCZOS)

  # Run an inference
  common.set_input(interpreter, image)
  interpreter.invoke()

  #Best classes
  classes = classify.get_classes(interpreter, top_k=1)

  #Ergebnis printen
  for c in classes:
    print('%s: %.5f' % (labels.get(c.id, c.id), c.score))

  #If unknown
  if not classes:
      return {
          "label": "unknown",
          "confidence": 0.0    
      }

  # Store best result
  result = classes[0]

  # Resturn result
  return {     
    "label": labels.get(result.id, str(result.id)),
    "confidence": float(result.score)
  } 