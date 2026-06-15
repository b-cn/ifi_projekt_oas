#include <opencv2/opencv.hpp>
#include <opencv2/dnn.hpp>
#include <vector>
#include <iostream>
using namespace std;

int main()
{
    // Modell laden
    cout << "Lade Modell..." << endl;
    cv::dnn::Net net = cv::dnn::readNet("model/best.onnx"); // Platzhaltername
    cout <<"Modell sollte da sein" << endl;
    if (net.empty())
    {
        cout << "Modell could not run" << endl;
        return -1;
    }

    // Bild laden
    cv::Mat image = cv::imread("../lkw2.jpg"); // nur ein Testbild

    // Bild vorbereiten (YOLO typische maße)
    cv::Mat blob = cv::dnn::blobFromImage(
        image,
        1.0 / 255.0,
        cv::Size(640, 640),
        cv::Scalar(),
        true,
        false);

    net.setInput(blob);

    // Hier werde ich sobald das Modell fertig ist schauen was es für Outputs gibt um zu schauen wie ich das von Büsra gezeichnete
    // vergleichen kann
    cv::Mat output = net.forward();

    cout << "Output dimensions: " << output.dims << endl;

    return 0;

    /* so könnte der Vergleich aussehen
    cv::Rect scale = Büsras gezeichnete Box; 
    cv::Rect truck = YOLO Ergebnisse;

    if (!(scale.contains(truck.tl()) && //Schaut ob obere linke ecke über der Waage ist
          scale.contains(truck.br()))) //Schaut ob untere rechte ecke über der Waage ist
    {
        cout << "LWK parkt falsch, bitte neu parken!" << endl;
    }else{
        cout << "LWK ist korrekt geparkt!" << endl;
    }*/
}