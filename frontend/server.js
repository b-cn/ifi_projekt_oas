const express = require("express");
const multer = require("multer");
const FormData = require("form-data");
const fetch = require("node-fetch").default;
/*
Dieses Skript startet einen Express-Server, der Bilddateien vom Frontend entgegennimmt
und sie an einen separaten KI-Server zur Analyse weiterleitet. Die Datei wird mit multer
im Arbeitsspeicher gespeichert und anschließend als FormData an den Analyse-Endpunkt
gesendet. Dadurch dient dieser Server als Vermittler zwischen Benutzeroberfläche und
Bildanalyse-Backend.
*/

const app = express();
const port = 3000;

const upload = multer();

app.use(express.static("public"));

/*
Diese Route verarbeitet den Upload eines einzelnen Bildes. Das Bild muss im Formularfeld
"image" übergeben werden. multer liest die Datei ein und stellt sie über req.file bereit.
Danach wird das Bild als FormData an den KI-Server weitergeleitet und das Analyseergebnis
wird an den Client zurückgegeben.
*/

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

    if (!response.ok) {
      const result = await response.json();
      res.status(400).json(result);
    }

    const result = await response.json();
    res.json(result);
  } catch (error) {
    console.error("Fehler beim Upload/Analyse:", error.message);

    if (
      error.code === "ECONNREFUSED" ||
      error.message.includes("fetch failed")
    ) {
      return res.status(503).json({
        error: "KI-Server wurde noch nicht gestartet!",
      });
    }

    res.status(500).json({
      error: "Analyse fehlgeschlagen",
    });
  }
});

app.listen(port, "0.0.0.0", () => {
  console.log(`Server läuft auf http://localhost:${port}`);
});
