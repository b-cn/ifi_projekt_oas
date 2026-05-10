# For 1 image
from inference import InferenceEngine
import sys
import json

engine = InferenceEngine()

result = engine.run(sys.argv[1])

# Extract confidence
#c = result["confidence"]
label = result["label"]

# Decision
#final_result = c > 0.85
final_result = label == "correct"

print(json.dumps({
    "result": final_result
}))

# For 2 images
#from inference import InferenceEngine
#import sys
#import json

#engine = InferenceEngine()

#img1 = sys.argv[1]
#img2 = sys.argv[2]

#result1 = engine.run(img1)
#result2 = engine.run(img2)

# Extract confidence
#c1 = result1["confidence"]
#c2 = result2["confidence"]

# Decision
#if c1 > 0.85 and c2 > 0.85:
#    final_result = True
#else:
#    final_result = False

#print(json.dumps({
#    "result": final_result
#}))