#include "engine.hpp"
#include <opencv2/opencv.hpp>
#include <iostream>
#include <filesystem>
#include <vector>
#include <string>

// Basically everything has been stolen from https://github.com/FourierMourier/yolov8-onnx-cpp
// I've just reformatted and simplified everything for this project
// You should be able to run Infer in a loop at max speed, which was as issue in the original project
// Additionally, I removed all but Detection tasks, as this was whats important to me :)

//add to the comment thank you to Büsra your code of draw_scale.cpp was very helpful for the argument code
int main(int argc, char* argv[])
{
    std::wstring modelPath = L"../ai/model/best.onnx";
    const char* logid = "yolo_inference";
    const char* provider = "CPU"; // or "CUDA"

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

    std::vector<Detection> detections = inferencer.infer(image, 0.1f, 0.5f);

    for (const auto& detection : detections) {
        cv::rectangle(image, detection.box, cv::Scalar(0, 255, 0), 2);
        std::cout << "Detection: Class=" << detection.class_id << ", Confidence=" << detection.confidence
            << ", x=" << detection.box.x << ", y=" << detection.box.y
            << ", width=" << detection.box.width << ", height=" << detection.box.height << std::endl;
    }

    // create output directory and save annotated image instead of showing it
    //saves the output in directory name outputs, with the same name as the input image but with _out appended to the name
    try {
        std::filesystem::path outDir = std::filesystem::path("outputs");
        std::filesystem::create_directories(outDir);
        std::filesystem::path inPath(imagePath);
        std::string outName = inPath.stem().string() + std::string("_out.jpg");
        std::filesystem::path outPath = outDir / outName;
        if (cv::imwrite(outPath.string(), image)) {
            std::cout << "Saved annotated image to: " << outPath.string() << std::endl;
        } else {
            std::cerr << "Failed to save annotated image to: " << outPath.string() << std::endl;
        }
    } catch (const std::exception& e) {
        std::cerr << "Error saving output image: " << e.what() << std::endl;
    }

    return 0;
}