from fastapi import FastAPI, File, UploadFile
import os

USE_CORAL = os.getenv("USE_CORAL", "false").lower() == "true"

if USE_CORAL:
    from .inference_coral import run_inference
else:
    from .inference_dummy import run_inference

app = FastAPI()

@app.get("/health")
async def health_check():
    return {
        "status": "ok",
        "coral_enabled": USE_CORAL
    }

@app.post("/predict")
async def predict_route(
    image: UploadFile = File(...)
):
    image_bytes = await image.read()

    result = run_inference(image_bytes)

    return {
        "label": result["label"],
        "confidence": result["confidence"]
    }
