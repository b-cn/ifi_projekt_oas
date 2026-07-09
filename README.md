# Object Detection

Hier ist eine Anleitung für, dass ausführen des Object Detection Modells.

## Waage einzeichnen

1. Über den Terminal zu ```draw_scale``` navigieren

```bash
cd .\detection\
cd .\draw_scale\
```
2. ```draw_scale``` kompilieren
```bash
cl /EHsc /std:c++17 /I C:\Users\user\opencv\build\include draw_scale.cpp /link /LIBPATH:C:\Users\user\opencv\build\x64\vc16\lib opencv_world4120.lib
```
3. ```draw_scale``` ausführen
```bash
.\draw_scale.exe ..\BeispielBild.jpg
```
4. ```main``` kompilieren und ausführen

## Api starten
1. Über den Terminal zum ```api``` Verzeichnis navigieren

```bash
cd .\api\
```
2. Api starten
```bash
dotnet run
```

## Frontend starten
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