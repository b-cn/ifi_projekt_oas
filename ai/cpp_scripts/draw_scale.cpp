//ausführen: ./outputdatei(.exe) ../test.jpg

#include <opencv2/opencv.hpp>
#include <array>
#include <iostream>

struct ScaleData { //statt globale variablen in einem struct bündeln
    std::array<cv::Point2f, 4> scale_points{};
    int count = 0;
    cv::Mat img;
    std::string name = "4 Punkte auswaehlen, um die Waage zu definieren";
};

void onMouse(int event, int x, int y, int, void* userdata)
{
    ScaleData* scale = static_cast<ScaleData*>(userdata); //void* in ScaleData* umwandeln, pointer auf state struct (keine kopie)
    if (event != cv::EVENT_LBUTTONDOWN || scale->count >= 4) return; //nur auf linksklick reagieren und maximal 4 Punkte zulassen
    
    scale->scale_points[scale->count++] = cv::Point2f(x, y); 
    cv::circle(scale->img, {x, y}, 6, {0, 200, 255}, -1); // punkt auf bild malen

    if (scale->count > 1) {
        cv::line(scale->img, scale->scale_points[scale->count - 2], scale->scale_points[scale->count - 1], {0, 200, 255}, 2);
    }
    if (scale->count == 4) {
        cv::line(scale->img, scale->scale_points[3], scale->scale_points[0], {0, 200, 255}, 2); 
        cv::putText(scale->img, "Druecke 's' zum Speichern", {10, scale->img.rows - 20}, cv::FONT_HERSHEY_SIMPLEX, 0.5, {0, 255, 0}, 2);
    } //reset taste todo

    cv::imshow(scale->name, scale->img);  //Bild aktualisieren        
}

std::array<cv::Point2f, 4> draw_scale(const std::string& image_path) {
    ScaleData scale;
    scale.img = cv::imread(image_path); // Bild laden
    if (scale.img.empty()) {
        std::cerr << "Fehler beim Laden des Bildes: " << image_path << std::endl;
        return {};
    }

    cv::namedWindow(scale.name);
    cv::setMouseCallback(scale.name, onMouse, &scale); //&scale: referenz auf scale struct übergeben

    cv::putText(scale.img, "q/esc: quit", {10, 30}, cv::FONT_HERSHEY_SIMPLEX, 0.5, {0, 0, 255}, 2); // anweisungen auf dem Bild anzeigen
    cv::putText(scale.img, "Reihenfolge: oben links, oben rechts", {10, 60}, cv::FONT_HERSHEY_SIMPLEX, 0.3, {0, 0, 255}, 1); 
    cv::putText(scale.img, "unten rechts, unten links", {10, 90}, cv::FONT_HERSHEY_SIMPLEX, 0.3, {0, 0, 255}, 1); 

    cv::imshow(scale.name, scale.img); 

    while (true) {
        int key = cv::waitKey(0) & 0xFF; 
        if (key == 's' && scale.count == 4) { 
            for (int i = 0; i <= 3; i = i + 2) {
                cv::Point2f p = scale.scale_points[i];
                std::cout << p.x << ", " << p.y << std::endl;
            }
            break;
        }
        if (key == 'q' || key == 27) break;
    }
    return scale.scale_points; 
}

int main(int argc, char* argv[])
{
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <image_path>" << std::endl;
        return 1;
    }

    std::array<cv::Point2f, 4> points = draw_scale(argv[1]);


    cv::FileStorage file("../data.json", cv::FileStorage::WRITE);

    file << "coordinates" << "[";
    for (int i = 0; i <= 3; i = i + 2){     //auto wie var, & steht für referenz, nimmt nur das 
        file << "{";
        file << "x" << points[i].x;
        file << "y" << points[i].y;
        file << "}";
    }
    file << "]";
    file.release();
    
    std::cout << "Koordinaten gespeichert in data.json" << std::endl;

    std::array<cv::Point2f, 2> pointsLoaded;
    cv::FileStorage fileRead("../data.json", cv::FileStorage::READ);

    cv:: FileNode coords = fileRead["coordinates"];

    if (coords.isSeq()) {
        for (int i = 0; i < (int)coords.size(); i++) {
            cv::FileNode item = coords[i];
            pointsLoaded[i].x = (float)item["x"];
            pointsLoaded[i].y = (float)item["y"];
        }
    }
    fileRead.release();
    
    std::cout << "geladene Koordinaten:" << std::endl;
    for (int i = 0; i < 2; i++) {
        std::cout << "Punkt " << i << ": (" << pointsLoaded[i].x << ", " << pointsLoaded[i].y << ")" << std::endl;
    }   

}