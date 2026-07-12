#include "engine.hpp"
#include <opencv2/opencv.hpp>
#include <iostream>
#include <filesystem>
#include <vector>
#include <string>
#include <nlohmann/json.hpp>

// Basically everything has been stolen from https://github.com/FourierMourier/yolov8-onnx-cpp
// I've just reformatted and simplified everything for this project
// You should be able to run Infer in a loop at max speed, which was as issue in the original project
// Additionally, I removed all but Detection tasks, as this was whats important to me :)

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


std::array<cv::Point2f, 2> loadScaleCoordinates(const std::string& jsonFilePath) {
    std::array<cv::Point2f, 2> points;

    if (!std::filesystem::exists(jsonFilePath) || std::filesystem::file_size(jsonFilePath) == 0) {
        throw std::runtime_error("JSON-Datei mit Waagenkoordinaten existiert nicht oder ist leer");
    } 

    cv::FileStorage fileRead;
    try{
        cv::FileStorage fileRead(jsonFilePath, cv::FileStorage::READ);
    }
    catch (const cv::Exception& e) {
        throw std::runtime_error("Fehler beim Öffnen der JSON-Datei: " + std::string(e.what()));
    }
   
    if (!fileRead.isOpened()) {
        throw std::runtime_error("JSON-Datei konnte nicht geöffnet werden");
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

int main(int argc, char* argv[])
{
    try {
        std::wstring modelPath = L"best.onnx";
        const char *logid = "yolo_inference";
        const char *provider = "CPU"; // or "CUDA"
        if (argc < 2) {
            std::cerr << "Usage: " << (argc > 0 ? argv[0] : "engine_app.exe") << " <image-path>" << std::endl;
            return -1;
        }
        YoloInferencer inferencer(modelPath, logid, provider);

        std::string imagePath = argv[1]; // Get image path from command line argument
        cv::Mat image = cv::imread(imagePath);

        if (image.empty()) {
            throw std::runtime_error("Error: Unable to load: " + imagePath + "!");
        }
        
        int new_width = 640;
        int new_height = 480;

        cv::Mat resized_image;

        cv::resize(image, resized_image, cv::Size(new_width, new_height));

        image = resized_image;
        
        std::vector<Detection> detections = inferencer.infer(image, 0.1f, 0.5f);

        // Waagenkoordinaten von JSON-Datei auslesen
        std::filesystem::path jsonPath("data.json");

        std::array<cv::Point2f, 2> pointsLoaded = loadScaleCoordinates(jsonPath.string());

        /*
        Wert Initialisierung
        W fuer Waage, P fuer Bbox-Punkte
        w1 = von json 1.. wert paare
        w2 = von json 0. wert paare
        p1 = von code
        p2 =  px1 + width, py1 - height
        */
        float wx1 = pointsLoaded[0].x;
        float wy1 = pointsLoaded[0].y;
        float wx2 = pointsLoaded[1].x;
        float wy2 = pointsLoaded[1].y;

        float px1;
        float py1;
        float px2;
        float py2;

        for (const auto &detection : detections)
        {
            cv::rectangle(resized_image, detection.box, cv::Scalar(0, 255, 0), 2);
            //std::cout << "Detection: Class=" << detection.class_id << ", Confidence=" << detection.confidence
                //     << ", x=" << detection.box.x << ", y=" << detection.box.y
                //     << ", width=" << detection.box.width << ", height=" << detection.box.height << std::endl;
            px1 = detection.box.x;
            py1 = detection.box.y;
            px2 = px1 + detection.box.width;
            py2 = py1 + detection.box.height;
        }

        //cv::imshow("output", image);
        //cv::waitKey(0);

        // Initialisiert mit Happy Path Rückgabe
        responseObject response = responseObject(true, "LKW Position ist korrekt");

        // Wenn Bedingungen nicht zutrifft, response variablen werden geändert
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

    
        // create output directory and save annotated image instead of showing it
        //saves the output in directory name outputs, with the same name as the input image but with _out appended to the name
        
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