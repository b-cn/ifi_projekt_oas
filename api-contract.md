# API für Positionsanalyse
Stand: 16.05.26

## URL

http://localhost:5129

## Endpunkte

### POST /analyse
Prüft ein bzw. zwei Bild/er eines LKW auf korrekte Positionierung am Wiegeplatz.

**Request**

Content-Type: multipart/form-data

| Feld  | Typ         | Beschreibung                     |
|-------|-------------|----------------------------------|
| image | Bilddatei   | 1 Foto des LKW |


Erlaubte Dateiformate: jpg, jpeg, png

Maximale Dateigröße: **10** MB pro Bild

Verzeichnis der gespeicherten Dateien: ./Api/images/

**Response 200: Erfolg**
```json
{
    "result":     true
}
```
**Response 400: Fehlerhafte Anfrage**
```json
{
    "errors.Image[0]": "Ungültiges Dateiformat. Erlaubte Formate: JPG, JPEG, PNG."
}
```
Mögliche Fehlermeldungen:
- "Ungültiges Dateiformat. Erlaubte Formate: JPG, JPEG, PNG."
- "Die Datei ist zu groß. Maximum: 10 MB."
- "Die Datei ist leer."

**Response 500: Interner Fehler** (folgt)
```json
{
    "errors": "Interner Serverfehler."
}
```

---

### Response DTO

| Feld        | Typ    | Beschreibung                 |
|-------------|--------|------------------------------|
| label       | bool   | Positionswert true/false     |
| description | string | Positionswert lesbar machen  |
| message     | string | Beschreibung des Ergebnisses |
