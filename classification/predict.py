from inference import InferenceEngine
import sys
import json
import os

"""
Dieses Skript führt eine Bildklassifikation mithilfe der InferenceEngine aus.
Der Bildpfad wird als erstes Kommandozeilenargument übergeben. Das erkannte
Label wird anschließend geprüft und als boolesches Ergebnis im JSON-Format
ausgegeben.
"""


def main():
    if len(sys.argv) < 2:
        raise ValueError("Kein Bildpfad gegeben")

    image_path = sys.argv[1]

    if not os.path.exists(image_path):
        raise FileNotFoundError(f"Bild wurde nicht gefunden: {image_path}")

    engine = InferenceEngine()

    result = engine.run(image_path)

    label = result["label"]

    final_result = label == "correct"

    return {"result": final_result}


if __name__ == "__main__":
    try:
        result = main()
        print(json.dumps(result))

    except (FileNotFoundError, ValueError, RuntimeError, OSError) as e:
        error_response = {"error": str(e)}
        print(json.dumps(error_response), file=sys.stderr)
        sys.exit(1)

    except Exception as e:
        error_response = {"error": f"Unexpected {str(e)}"}
        print(json.dumps(error_response), file=sys.stderr)
        sys.exit(1)
