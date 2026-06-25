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

// Variablen als public gesetzt damit man darauf zugreifen kann, wahrscheinlich kein Best Practice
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

int main(int argc, char* argv[])
{
    std::wstring modelPath = L"../ai/model/best.onnx";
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
        std::cerr << "Error: Unable to load: " << imagePath << "!" << std::endl;
        return -1;
    }
/*
    int new_width = 640;
    int new_height = 480;

         // Create an empty Mat object for the resized image
        cv::Mat resized_image;

        // Resize the image
        cv::resize(image, resized_image, cv::Size(new_width, new_height));

        image = resized_image;
     */
    std::vector<Detection> detections = inferencer.infer(image, 0.1f, 0.5f);
    cv::Mat outputImg = inferencer.getLetterboxedFrame();

    // Waage Koordinaten von JSON Datei auslesen
    std::filesystem::path jsonPath("../ai/data.json");
    if (!std::filesystem::exists(jsonPath) || std::filesystem::file_size(jsonPath) == 0) {
        std::cerr << "JSON-Datei mit Waagenkoordinaten existiert nicht oder ist leer" << std::endl;
        return -1;
    }

    std::array<cv::Point2f, 2> pointsLoaded;
    cv::FileStorage fileRead(jsonPath.string(), cv::FileStorage::READ);

    if (!fileRead.isOpened()) {
        std::cerr << "Die JSON-Datei konnte nicht geöffnet werden" << std::endl;
        return -1;
    }

    cv::FileNode coords = fileRead["coordinates"];

    if (coords.empty() || !coords.isSeq() || coords.size() != 2)
    {
        std::cerr << "Fehlerhafte JSON-Datei, Koordinaten konnten nicht geladen werden" << std::endl;
        return -1;
    }
    else 
    {
        for (int i = 0; i < (int)coords.size(); i++)
        {
            cv::FileNode item = coords[i];
            pointsLoaded[i].x = (float)item["x"];
            pointsLoaded[i].y = (float)item["y"];
        }
    }
    fileRead.release();

    /*
    Wert Initialisierung
    W fuer Waage, P fuer Punkt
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
        cv::rectangle(image, detection.box, cv::Scalar(0, 255, 0), 2);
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

    /*
    Berechnung zu prüfen ob LKW innerhalb Waage ist
    px1 > wx1
    py1 > wy1
    px2 < wx2
    py2 < wy2
    
    std::cout << "px1= " << px1 << std::endl;
    std::cout << "py1= " << py1 << std::endl;
    std::cout << "px2= " << px2 << std::endl;
    std::cout << "py2= " << py2 << std::endl;
    std::cout << "wx1= " << wx1 << std::endl;
    std::cout << "wy1= " << wy1 << std::endl;
    std::cout << "wx2= " << wx2 << std::endl;
    std::cout << "wy2= " << wy2 << std::endl;
    */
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

    // std::cout << "Result: " << std::boolalpha << response.result << std::endl;
    // std::cout << "Message: " << response.message << std::endl;
    // create output directory and save annotated image instead of showing it
    //saves the output in directory name outputs, with the same name as the input image but with _out appended to the name
    try {
        std::filesystem::path outDir = std::filesystem::path("outputs");
        std::filesystem::create_directories(outDir);
        std::filesystem::path inPath(imagePath);
        std::string outName = inPath.stem().string() + std::string("_out.jpg");
        std::filesystem::path outPath = outDir / outName;
        if (cv::imwrite(outPath.string(), outputImg))
        {
            // std::cout << "Saved annotated image to: " << outPath.string() << std::endl;
        }
        else
        {
            // std::cerr << "Failed to save annotated image to: " << outPath.string() << std::endl;
        }
    } catch (const std::exception& e) {
        //std::cerr << "Error saving output image: " << e.what() << std::endl;
    }
    nlohmann::json jsonResponse;
    jsonResponse["result"] = response.result;
    jsonResponse["message"] = response.message;

    std::cout << jsonResponse.dump() << std::endl;

    return 0;
}