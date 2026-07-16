from inference import InferenceEngine
import sys
import json

engine = InferenceEngine()

result = engine.run(sys.argv[1])

# Extract label
label = result["label"]

final_result = label == "correct"

print(json.dumps({
    "result": final_result
}))
