# API für Positionsanalyse
Stand: 04.05.26

## URL

http://localhost:5129

## Endpunkte

### POST /analyse
Prüft zwei Bilder eines LKW auf korrekte Positionierung am Wiegeplatz.

**Request**

Content-Type: multipart/form-data

| Feld     | Typ                 | Beschreibung                       |
|----------|---------------------|------------------------------------|
| _upload_ | Multipart/Form-Data | Fotos des LKW von links und rechts |


Erlaubte Dateiformate: jpg, png

Maximale Dateigröße: **5** MB pro Bild

**Response 200: Erfolg**
```json
{
    "string":     correct/incorrect
}
```

