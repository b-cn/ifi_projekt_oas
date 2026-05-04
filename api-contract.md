# API für Positionsanalyse
Stand: 04.05.26

## URL

http://localhost:5129

## Endpunkte

### POST /analyse
Prüft zwei Bilder eines LKW auf korrekte Positionierung am Wiegeplatz.

**Request**

Content-Type: multipart/form-data

| Feld   | Typ         | Beschreibung                         |
|--------|-------------|--------------------------------------|
| upload | Bilddateien | 2 Fotos des LKW: links und rechts |


Erlaubte Dateiformate: jpg, jpeg, png

Maximale Dateigröße: **5** MB pro Bild

Verzeichnis der gespeicherten Dateien: ./Api/images/

**Response 200: Erfolg**
```json
{
    "string":     correct/incorrect
}
```

