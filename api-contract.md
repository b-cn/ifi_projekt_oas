# API für Positionsanalyse
Stand: 04.05.26

## URL

http://localhost:5129

## Endpunkte

### POST /analyse
Prüft zwei Bilder eines LKW auf korrekte Positionierung am Wiegeplatz.

**Request**

Content-Type: multipart/form-data

| Feld   | Typ       | Pflicht | Beschreibung            |
|--------|-----------|---------|-------------------------|
| _pic1_ | Bilddatei | ja      | Foto des LKW von links  |
| _pic2_ | Bilddatei | ja      | Foto des LKW von rechts |


Erlaubte Dateiformate: jpg, png

Maximale Dateigröße: **5** MB pro Bild

**Response 200: Erfolg**
```json
{
    "result":     true,
    "confidence": 0.99
}
```

