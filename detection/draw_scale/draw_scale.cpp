/**
 * Erstellt eine interaktive Kalibrierungsoberflaeche, mit der vier Punkte auf einem Eingabebild ausgewaehlt werden koennen,
 * um den "Ok-Bereich" zu definieren. Das Bild wird zunaechst ueber den uebergebenen Dateipfad
 * geladen und auf eine feste Groeße skaliert. Anschließend wird ein OpenCV-Fenster geoeffnet, in dem der Benutzer per
 * Mausklick vier Eckpunkte auswaehlen kann. Die ausgewaehlten Punkte werden im Bild visualisiert und als Array zurueckgegeben.
 *
 * @param image_path Pfad zum Eingabebild, auf dem die Skalierungs-/Waagenpunkte ausgewaehlt werden sollen.
 *
 * @return std::array<cv::Point2f, 4> Array mit den vier ausgewaehlten Bildkoordinaten der Kalibrierungspunkte.
 * Hinweis: Falls das Bild nicht geladen werden konnte, wird ein leeres Array zurueckgegeben.
 * Aufuehren ueber: ./outputdatei(.exe) ../test.jpg
 */

#include <opencv2/opencv.hpp>
#include <array>
#include <iostream>

struct ScaleData { //statt globale variablen in einem struct buendeln
    std::array<cv::Point2f, 4> scale_points{};
    int count = 0;
    cv::Mat img;
    std::string name = "4 Punkte auswaehlen, um die Waage zu definieren";
};

/**
 * Diese Methode stellt eine Callback-Funktion fuer Mausereignisse innerhalb des OpenCV-Fensters zur verfuegung. 
 * Bei einem Linksklick wird die aktuelle Mausposition als Kalibrierungspunkt gespeichert und direkt im Bild markiert. 
 * Nach Auswahl mehrerer Punkte
 * werden Verbindungslinien zwischen den Punkten gezeichnet. Sobald vier Punkte gesetzt wurden, wird der
 * definierte Bereich geschlossen und ein Hinweis zum Speichern eingeblendet.
 *
 * @param event Typ des ausgeloesten Mausereignisses (hier wird ausschließlich ein linker Mausklick verarbeitet).
 * @param x X-Koordinate des Mauszeigers im Bild.
 * @param y Y-Koordinate des Mauszeigers im Bild.
 * @param userdata Zeiger auf die aktuelle ScaleData-Struktur, um den Zustand der Punktauswahl zu verwalten.
 */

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
    int new_width = 640;
    int new_height = 480;
 
    // Create an empty Mat object for the resized image
    cv::Mat resized_image;
 
    // Resize the image
    cv::resize(scale.img, resized_image, cv::Size(new_width, new_height));

    scale.img = resized_image;

    cv::namedWindow(scale.name);
    cv::setMouseCallback(scale.name, onMouse, &scale); //&scale: referenz auf scale struct uebergeben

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
    for (int i = 0; i <= 3; i = i + 2){   
        file << "{";
        file << "x" << points[i].x;
        file << "y" << points[i].y;
        file << "}";
    }
    file << "]";
    file.release();
    
    std::cout << "Koordinaten gespeichert in data.json" << std::endl;
    return 0; 
}