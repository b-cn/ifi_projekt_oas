const express = require('express');
const multer = require('multer');
const FormData = require('form-data');
const fetch = require('node-fetch').default;

const app = express();
const port = 3000;

const upload = multer();

app.use(express.static('public'));

app.post('/upload', upload.array('images', 2), async (req, res) => {
    try {

        // Dummy response (am samstag wird mit api gruppe dann gemergt)
        // res.json({
        //     position: "OK",
        //     fazit: "Test erfolgreich (keine echte Analyse)"
        // });
      const formData = new FormData();

      req.files.forEach(file => {

        formData.append("images", file.buffer, {
          filename: file.originalname
        });
      });
        
        const response = await fetch("http://localhost:5129/analyse", {
            method: "POST",
            body: formData
        });

        const result = await response.json();
        res.json(result);

    } catch (error) {
        console.error(error);
        res.status(500).json({ error: "Analyse fehlgeschlagen" });
    }
});

app.listen(port, '0.0.0.0', () => {
    console.log(`Server läuft auf http://localhost:${port}`);
});