#include <opencv2/opencv.hpp>
#include <opencv2/dnn.hpp>
#include <iostream>


cv::Mat preprocessImage(const std::string& imagePath, int targetSize = 640) {
    // Bild laden
    cv::Mat srcImage = cv::imread(imagePath);
    if (srcImage.empty()) {
        std::cerr << "Fehler beim Laden des Bildes: " << imagePath << std::endl;
        return cv::Mat();
    }

    // YOLOv8 erwartet 640x640, RGB, normalisiert 0–1
    cv::Mat blob;
    cv::dnn::blobFromImage(
        srcImage,
        blob,
        1.0 / 255.0,
        cv::Size(targetSize, targetSize),
        cv::Scalar(0, 0, 0),
        true,   // BGR → RGB
        false   // nicht croppen
    );

    return blob;
    /* der output kann kein ö 
    1 = Batch size
    3 = RGB‑Kanäle
    640 = Höhe
    640 = Breite
    */
}
int main() {
    cv::Mat blob = preprocessImage("../test.jpg");

    if (blob.empty()) {
        std::cout << "Preprocessing fehlgeschlagen" << std::endl;
        return 1;
    }

    std::cout << "Blob Größe: " 
              << blob.size[0] << "x"
              << blob.size[1] << "x"
              << blob.size[2] << "x"
              << blob.size[3] << std::endl;

    return 0;
}