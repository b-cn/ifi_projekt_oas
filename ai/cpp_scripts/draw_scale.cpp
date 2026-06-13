//ausführen: ./outputdatei(.exe) ../test.jpg

#include <opencv2/opencv.hpp>
#include <array>
#include <iostream>

struct State { //statt globale variablen in einem struct bündeln
    std::array<cv::Point2f, 4> scale_points{};
    int count = 0;
    cv::Mat img;
    std::string name = "4 Punkte auswaehlen, um die Waage zu definieren";
};

void onMouse(int event, int x, int y, int, void* userdata)
{
    State* state = static_cast<State*>(userdata); //void* in State* umwandeln, pointer auf state struct (keine kopie)
    if (event != cv::EVENT_LBUTTONDOWN || state->count >= 4) return; //nur auf linksklick reagieren und maximal 4 Punkte zulassen
    
    state->scale_points[state->count++] = cv::Point2f(x, y); 
    cv::circle(state->img, {x, y}, 6, {0, 0, 255}, -1); // unkt auf bild malen
    
    cv::imshow(state->name, state->img);  //Bild aktualisieren        
}

std::array<cv::Point2f, 4> draw_scale(const std::string& image_path) {
    State state;
    state.img = cv::imread(image_path); // Bild laden
    if (state.img.empty()) {
        std::cerr << "Fehler beim Laden des Bildes: " << image_path << std::endl;
        return {};
    }

    cv::namedWindow(state.name);
    cv::setMouseCallback(state.name, onMouse, &state); //&state referenz auf state struct übergeben

    cv::putText(state.img, "s: save, q/esc: quit", {10, 30}, cv::FONT_HERSHEY_SIMPLEX, 0.5, {0, 0, 255}, 2); // anweisungen auf dem Bild anzeigen
    cv::putText(state.img, "oben rechts, oben links", {10, 60}, cv::FONT_HERSHEY_SIMPLEX, 0.3, {0, 0, 255}, 1); 
    cv::putText(state.img, "unten links, unten rechts", {10, 90}, cv::FONT_HERSHEY_SIMPLEX, 0.3, {0, 0, 255}, 1); 

    cv::imshow(state.name, state.img); 

    while (true) {
        int key = cv::waitKey(0) & 0xFF; 
        if (key == 's' && state.count == 4) { 
            for (auto& p : state.scale_points)     //auto wie var, & steht für referenz
                std::cout << p.x << ", " << p.y << std::endl;  //konsolenausgabe 
            break;
        }
        if (key == 'q' || key == 27) break; // q oder esc zum beenden
    }  
    return state.scale_points; 
}

int main(int argc, char* argv[])
{
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <image_path>" << std::endl;
        return 1;
    }
    draw_scale(argv[1]);
    return 0;
}