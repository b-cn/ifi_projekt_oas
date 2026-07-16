#include <opencv2/opencv.hpp>
#include <array>
#include <iostream>

/**
 * Verwaltet den Zustand der interaktiven Kalibrierung zur Definition des Erkennungsbereichs.
 * Die Klasse stellt alle Informationen bereit, die fuer die Auswahl der Kalibrierungspunkte benoetigt werden
 * und ermoeglicht das Laden eines Bildes, die interaktive Punktauswahl sowie die Rueckgabe der erfassten Koordinaten.
 */

struct ScaleData { //statt globale variablen werden alle relevanten Informationen in einem struct gebuendelt
    std::array<cv::Point2f, 4> scale_points{};
    int count = 0;
    cv::Mat img;
    std::string name = "4 Punkte auswaehlen, um die Waage zu definieren";
};

/**
 * Verarbeitet Mausereignisse im Kalibrierungsfenster.
 * Jeder Linksklick fuegt einen neuen Kalibrierungspunkt hinzu.
 * Die Punkte werden direkt im Bild markiert und miteinander verbunden.
 * Nach Auswahl des vierten Punktes wird die Flaeche geschlossen.
 *
 * Der aktuelle Zustand wird ueber userdata uebergeben, da OpenCV Callback-
 * Funktionen keinen direkten Zugriff auf Klassen- oder Funktionsvariablen haben.
 *
 * @param event Typ des Mausereignisses.
 * @param x X-Koordinate des Mauszeigers im Bild.
 * @param y Y-Koordinate des Mauszeigers im Bild.
 * @param flags Nicht verwendete OpenCV-Flags.
 * @param userdata Zeiger auf die aktuelle ScaleData-Instanz.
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
    }

    cv::imshow(scale->name, scale->img);  //Bild aktualisieren        
}

/**
* Laedt das angegebene Bild, skaliert es auf eine feste Groeße und oeffnet eine interaktive Oberflaeche zur Auswahl von vier Kalibrierungspunkten.
* Nach erfolgreicher Auswahl werden die Bildkoordinaten als Array zurueckgegeben.
*
* @param image_path Pfad zum Eingabebild.
* @return Array mit den vier ausgewaehlten Kalibrierungspunkten. Kann das Bild nicht geladen werden, wird ein leeres Array zurueckgegeben.
*/

std::array<cv::Point2f, 4> draw_scale(const std::string& image_path) {
    ScaleData scale;
    scale.img = cv::imread(image_path); 
    if (scale.img.empty()) {
        std::cerr << "Fehler beim Laden des Bildes: " << image_path << std::endl;
        return {};
    }
    int new_width = 640;
    int new_height = 480;
 
    // Erstelle ein leeres Mat-Objekt fuer das skalierte Bild
    cv::Mat resized_image;
 
    // Bildgroeße anpassen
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
    return scale.scale_points; // Array mit den vier ausgewaehlten Kalibrierungspunkten oder leeres Array bei fehlgeschlagenen Laden
}


/**
 * Programmeinstieg.
 *
 * Startet die manuelle Definition des Erkennungsbereichs und speichert
 * die ausgewaehlten Koordinaten fuer die spaetere Bildanalyse.
 *
 * @param argc Anzahl der Kommandozeilenargumente.
 * @param argv Kommandozeilenargumente.
 *
 * @return 0 bei erfolgreicher Ausfuehrung, sonst Fehlercode.
 */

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