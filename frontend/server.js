const express = require("express");
const multer = require("multer");
const FormData = require("form-data");
const fetch = require("node-fetch").default;

const app = express();
const port = 3000;

const upload = multer();

app.use(express.static("public"));

app.post("/upload", upload.single("image"), async (req, res) => {
  try {
    const formData = new FormData();

    formData.append("image", req.file.buffer, {
      filename: req.file.originalname,
    });

    const response = await fetch("http://localhost:5129/analyse", {
      method: "POST",
      body: formData,
    });

    const result = await response.json();

    if (!response.ok) {
      return res.status(response.status).json(result)
    }

    return res.json(result);
  } catch (error) {
    console.error("Fehler beim Upload/Analyse:", error.message);

    if (error.code === "ECONNREFUSED" || error.message.includes("fetch failed")) {
      return res.status(503).json({
        error: "KI-Server wurde noch nicht gestartet!"
      });
    }

    return res.status(500).json({ error: "Analyse fehlgeschlagen" });
  }
});

app.listen(port, "0.0.0.0", () => {
  console.log(`Server läuft auf http://localhost:${port}`);
});
