# Object Detection

## Übersicht

Dies ist das Object Detection Modell unseres Projekts. Für die Objekterkennung verwenden wir das ```YOLOv8n```-Modell, das mit der ```ONNX Runtime``` ausgeführt wird. Die Implementierung basiert auf einem [Open-Source-Projekt](https://github.com/K4HVH/YOLOv8-ONNXRuntime-CPP) und wurde für die Anforderungen unseres Projekts angepasst.

## Funktionen
- Objekterkennung mit **YOLOv8n**
- Schnelle Inferenz durch die **ONNX Runtime**
- Bildverarbeitung und Visualisierung mit **OpenCV**

## Vorraussetzungen
Für dieses Projekt werden folgende Komponenten benötigt:

- [ONNX Runtime](https://www.nuget.org/packages/Microsoft.ML.OnnxRuntime)
- [OpenCV](https://docs.opencv.org/2.4.13.7/doc/tutorials/introduction/windows_visual_studio_Opencv/windows_visual_studio_Opencv.html)
- [Microsoft Visual C++ (MSVC)](https://code.visualstudio.com/docs/cpp/config-msvc)
- [.NET SDK](https://learn.microsoft.com/en-us/dotnet/core/install/windows) (für die API)
- [Node.js](https://nodejs.org/en/download) (für das Frontend)

## Programm starten

### Waage einzeichnen

1. Über den Terminal zu ```draw_scale``` navigieren

```bash
cd .\detection\
cd .\draw_scale\
```

2. ```draw_scale``` ausführen
```bash
.\draw_scale.exe ..\BeispielBild.jpg
```
3. Zu ```main``` navigieren
```bash
cd ..
```
4. ```main``` ausführen
```bash
.\main.exe
```

### Api starten
1. Über den Terminal zum ```api``` Verzeichnis navigieren

```bash
cd .\api\
```
2. Api starten
```bash
dotnet run
```

### Frontend starten
1. Über den Terminal zum ```frontend``` Verzeichnis navigieren

```bash
cd .\frontend\
```
2. ```node.js``` starten
```bash
node server.js
```
Folgendes sollte angezeigt werden:
```bash
Server läuft auf http://localhost:3000
```