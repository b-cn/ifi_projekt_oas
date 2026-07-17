#include "engine.hpp"
#include <opencv2/opencv.hpp>
#include <iostream>
#include <filesystem>
#include <vector>
#include <string>
#include <nlohmann/json.hpp>

 /**
 * @file main.cpp
 * @brief Startpunkt der Fahrzeugpositionspruefung mit YOLO Object Detection.
 * Die Anwendung erkennt ein Fahrzeug mittels YOLO und ueberprueft anschließend,
 * ob sich die erkannte Bounding Box innerhalb eines definierten Zielbereichs befindet.
 * Der erlaubte Bereich wird aus einer JSON-Datei geladen.
 *
 * Ablauf:
 * 1. YOLO-Modell initialisieren.
 * 2. Eingabebild laden und vorbereiten.
 * 3. Objekterkennung durchfuehren.
 * 4. Erkannten Bereich mit Zielbereich vergleichen.
 * 5. Ergebnis als JSON ausgeben und Bild speichern.
 * Grundlage: https://github.com/FourierMourier/yolov8-onnx-cpp
 * Fuer das Projekt wurde es angepasst und vereinfacht
 */

struct responseObject
{
    bool result;
    std::string message;

    responseObject(bool result, std::string message)
    {
        this->result = result;
        this->message = message;
    }
};

 /**
 * @brief Laedt den erlaubten Positionsbereich aus einer JSON-Datei.
 * Die Koordinaten definieren zwei Eckpunkte des gueltigen Bereichs,
 * innerhalb dessen sich die erkannte Bounding Box befinden muss.
 * @param jsonFilePath Pfad zur JSON-Datei.
 * @return Zwei Bildkoordinaten des Zielbereichs.
 */
std::array<cv::Point2f, 2> loadScaleCoordinates(const std::string& jsonFilePath) {
    std::array<cv::Point2f, 2> points;

    if (!std::filesystem::exists(jsonFilePath) || std::filesystem::file_size(jsonFilePath) == 0) {
        throw std::runtime_error("JSON-Datei mit Waagenkoordinaten existiert nicht oder ist leer");
    } 

    cv::FileStorage fileRead;
    fileRead.open(jsonFilePath, cv::FileStorage::READ);
    if (!fileRead.isOpened()) {
        throw std::runtime_error("JSON-Datei konnte nicht geoeffnet werden");
    }
    
    cv::FileNode coords = fileRead["coordinates"];
    if (coords.empty() || !coords.isSeq() || coords.size() != 2) {
        throw std::runtime_error("Fehlerhafte JSON-Datei, Koordinaten konnten nicht geladen werden");
    }

    for (int i = 0; i < (int)coords.size(); i++) {
        cv::FileNode item = coords[i];
        points[i].x = (float)item["x"];
        points[i].y = (float)item["y"];
    }

    fileRead.release();
    return points;
} 

/**
 * @brief Hauptfunktion der Anwendung.
 * Startet die komplette Erkennungspipeline und ueberprueft anschließend,
 * ob sich das erkannte Objekt innerhalb des definierten Zielbereichs befindet.
 *
 * Kommandozeilenparameter: argv[1]: Pfad zum Eingabebild.
 *
 * Modellparameter:
 * modelPath:
 *   Pfad zum trainierten YOLO ONNX-Modell.
 * provider:
 *   Ausfuehrungsbackend der ONNX Runtime.
 *   Beispiele:
 *   - CPU
 *   - CUDA
 *
 * Ausgabe:
 *   JSON-Objekt mit:
 *   - result: true/false
 *   - message: Beschreibung der Position bzw. Korrektur
 * @return 0 bei erfolgreicher Verarbeitung.
 * @return Fehlercode bei auftretenden Problemen.
 */

int main(int argc, char* argv[])
{
    try {
        std::wstring modelPath = L"best.onnx";
        const char *logid = "yolo_inference";
        const char *provider = "CPU"; // Alternativ "CUDA"
        
        if (argc < 2) {
            std::cerr << "Usage: " << (argc > 0 ? argv[0] : "engine_app.exe") << " <image-path>" << std::endl;
            return -1;
        }
        
        YoloInferencer inferencer(modelPath, logid, provider);

        std::string imagePath = argv[1];
        cv::Mat image = cv::imread(imagePath);

        if (image.empty()) {
            throw std::runtime_error("Error: Unable to load: " + imagePath + "!");
        }

        if(image.cols != 640 || image.rows != 480) {
            int new_width = 640;
            int new_height = 480;

            cv::Mat resized_image;

            cv::resize(image, resized_image, cv::Size(new_width, new_height));

            image = resized_image;
        }
        
        std::vector<Detection> detections = inferencer.infer(image, 0.1f, 0.5f); // Confidence Threshold und IoU Threshold
        if (detections.empty()) {
            throw std::runtime_error("Keine Objekte erkannt!");
        }

        std::filesystem::path jsonPath("data.json");

        std::array<cv::Point2f, 2> pointsLoaded = loadScaleCoordinates(jsonPath.string());

        /*
        Wert Initialisierung
        W fuer Waage, P fuer Bbox-Punkte
        p1 = vom code
        p2 = p1.x + width, p1.y - height
        */
        float wx1 = pointsLoaded[0].x;
        float wy1 = pointsLoaded[0].y;
        float wx2 = pointsLoaded[1].x;
        float wy2 = pointsLoaded[1].y;

        float px1;
        float py1;
        float px2;
        float py2;
        
        // Bounding Box der erkannten Position auslesen
        for (const auto &detection : detections) 
        {
            cv::rectangle(image, detection.box, cv::Scalar(0, 255, 0), 2);
            //std::cout << "Detection: Class=" << detection.class_id << ", Confidence=" << detection.confidence
                //     << ", x=" << detection.box.x << ", y=" << detection.box.y
                //     << ", width=" << detection.box.width << ", height=" << detection.box.height << std::endl;
            px1 = detection.box.x;
            py1 = detection.box.y;
            px2 = px1 + detection.box.width;
            py2 = py1 + detection.box.height;
        }

        //Standardannahme: Fahrzeug befindet sich korrekt
        responseObject response = responseObject(true, "LKW Position ist korrekt");

        // Prueft, ob die Bounding Box außerhalb des erlaubten Bereichs liegt.
        if (px1 <= wx1)
        {
            response.result = false;
            response.message = "LKW muss mehr nach vorne";
        }
        else if (py1 <= wy1)
        {
            response.result = false;
            response.message = "LKW muss mehr nach rechts";
        }
        else if (px2 >= wx2)
        {
            response.result = false;
            response.message = "LKW muss mehr nach hinten";
        }
        else if (py2 >= wy2)
        {
            response.result = false;
            response.message = "LKW muss mehr nach links";
        }
        
        // Ausgabeverzeichnis "output" erstellen und das annotierte Bild dort speichern, anstatt es anzuzeigen
        std::filesystem::path outDir = std::filesystem::path("outputs");
        std::filesystem::create_directories(outDir);
        std::filesystem::path inPath(imagePath);
        std::string outName = inPath.stem().string() + std::string("_out.jpg");
        std::filesystem::path outPath = outDir / outName;
        cv::imwrite(outPath.string(), image);

        nlohmann::json jsonResponse;
        jsonResponse["result"] = response.result;
        jsonResponse["message"] = response.message;

        std::cout << jsonResponse.dump() << std::endl;

        return 0;
    } catch (const std::runtime_error& e) {
        std::cerr << "Runtime error: " << e.what() << std::endl;
        return 1; 
    } catch (const cv::Exception& e) {  
        std::cerr << "OpenCV error: " << e.what() << std::endl;
        return 1; 
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1; 
    } catch (...) {
        std::cerr << "Unbekannter Fehler" << std::endl;
        return 1; 
    } 
}