#include <opencv2/opencv.hpp>
#include <array>
#include <iostream>
#include <fstream>

/**
 * @file scale.cpp
 * @brief Interaktives Kalibrierungswerkzeug zur Definition einer Referenzlinie im Bild.
 *
 * Dieses Skript dient dazu, in einem Bild manuell zwei Punkte auszuwählen, aus denen
 * eine Referenz- oder Kalibrierungslinie berechnet wird. Die Linie wird später im
 * Kontext einer Bildsegmentierung verwendet, um segmentierte Maskenbereiche
 * relativ zu dieser Linie zu bewerten. Das Programm lädt ein Bild, skaliert es bei
 * Bedarf auf 640 x 480 Pixel, erlaubt die Auswahl von zwei Punkten per Mausklick und
 * speichert die Koordinaten der Linie in der Datei scale_line.json.
 */

/**
 * @struct ScaleData
 * @brief Speichert den aktuellen Zustand der interaktiven Linienkalibrierung.
 *
 * Die Struktur enthält die vom Benutzer gesetzten Linienpunkte, die Anzahl der bereits
 * ausgewählten Punkte, das aktuell angezeigte Bild sowie den Fensternamen. Sie wird an
 * den OpenCV-Mauscallback übergeben, damit dieser den Zustand während der Interaktion
 * verändern kann.
 */

struct ScaleData {
    std::array<cv::Point2f, 2> scale_points{}; // Speichert Anfangs- und Endpunkt der Kalibrierungslinie.
    int count = 0;                             // Anzahl der bereits gesetzten Punkte, maximal 2. 
    cv::Mat img;                               // Aktuelles Bild, in das Punkte und Linie eingezeichnet werden.
    std::string name = "Klicke Anfangs- und Endpunkt der Linie";
};

/**
 * @brief line_y_at_x - Berechnet den y-Wert einer Linie an einer bestimmten x-Position.
 *
 * Die Funktion bestimmt anhand zweier Punkte p1 und p2 die Steigung der Linie und
 * berechnet anschließend den y-Wert der Geraden an der übergebenen x-Koordinate.
 * Sie wird verwendet, um die ausgewählte Linie über die gesamte Bildbreite zu zeichnen.
 *
 * @param x X-Koordinate, für die der zugehörige y-Wert auf der Linie berechnet wird.
 * @param p1 Erster Punkt der Linie.
 * @param p2 Zweiter Punkt der Linie.
 * @return float Berechneter y-Wert der Linie an der Position x.
 *
 * @warning Wenn p1.x und p2.x identisch sind, entsteht eine Division durch 0.
 */

float line_y_at_x(float x, cv::Point2f p1, cv::Point2f p2) {
    float slope = (p2.y - p1.y) / (p2.x - p1.x);
    return p1.y + slope * (x - p1.x);
}

/**
 * @brief onMouse - Callback-Funktion für Mausklicks im OpenCV-Fenster.
 *
 * Diese Funktion wird von OpenCV automatisch aufgerufen, wenn im Bildfenster ein
 * Mausereignis auftritt. Bei einem linken Mausklick wird ein Punkt gespeichert und
 * visuell im Bild markiert. Sobald zwei Punkte gesetzt wurden, wird daraus eine Linie
 * berechnet und über die gesamte Bildbreite eingezeichnet.
 *
 * @param event Art des Mausereignisses, zum Beispiel cv::EVENT_LBUTTONDOWN.
 * @param x X-Koordinate des Mausereignisses im Bild.
 * @param y Y-Koordinate des Mausereignisses im Bild.
 * @param userdata Zeiger auf eine ScaleData-Struktur mit aktuellem Kalibrierungszustand.
 */

void onMouse(int event, int x, int y, int, void* userdata) {
    // Rückwandlung des allgemeinen userdata-Zeigers in die erwartete ScaleData-Struktur.
    ScaleData* scale = static_cast<ScaleData*>(userdata);
    if (event != cv::EVENT_LBUTTONDOWN || scale->count >= 2) return;
    
    scale->scale_points[scale->count++] = cv::Point2f(x, y);
    cv::circle(scale->img, cv::Point(x, y), 6, cv::Scalar(0, 255, 255), -1);
    
    // Sobald zwei Punkte gesetzt wurden, wird die Linie berechnet und eingezeichnet.
    if (scale->count == 2) {
        cv::Mat display = scale->img.clone();
        int h = display.rows, w = display.cols;
        
        // Linie soll von linker bis rechter Bildkante dargestellt werden.
        float x_start = 0;
        float x_end = w;

        // Berechnung der y-Werte der Linie am linken und rechten Bildrand.
        float y_start = line_y_at_x(x_start, scale->scale_points[0], scale->scale_points[1]);
        float y_end = line_y_at_x(x_end, scale->scale_points[0], scale->scale_points[1]);
        
        // Zeichnet die berechnete Referenzlinie rot in das Bild.
        cv::line(display, cv::Point(0, (int)y_start), cv::Point(w, (int)y_end), cv::Scalar(0, 0, 255), 2);
        
        // Aktualisiert das gespeicherte Bild mit der eingezeichneten Linie.
        scale->img = display.clone();
    }
    
    // Aktualisiert die Anzeige im OpenCV-Fenster.
    cv::imshow(scale->name, scale->img);
}

/**
 * @brief calibrate_line - Startet die interaktive Einzeichnung einer Kalibrierungslinie in einem Bild.
 *
 * Die Funktion lädt das Bild vom angegebenen Pfad, passt es bei Bedarf auf 640 x 480
 * Pixel an und öffnet ein OpenCV-Fenster. Der Benutzer kann zwei Punkte per Mausklick
 * setzen. Mit der Taste 's' werden die Koordinaten in scale_line.json gespeichert,
 * mit 'r' wird die Auswahl zurückgesetzt und mit 'q' oder Escape wird das Fenster
 * geschlossen. Die Funktion gibt die gesetzten Punkte zurück, sofern sie vorhanden sind.
 *
 * @param image_path Pfad zum Bild, in dem die Kalibrierungslinie gesetzt werden soll.
 * @return std::array<cv::Point2f, 2> Array mit Anfangs- und Endpunkt der Linie.
 */

std::array<cv::Point2f, 2> calibrate_line(const std::string& image_path) {
    ScaleData scale;
    scale.img = cv::imread(image_path);
    if (scale.img.empty()) {
        std::cerr << "Bild wurde nicht gefunden: " << image_path << std::endl;
        return {};
    }
    
    if (scale.img.rows != 480 || scale.img.cols != 640) {
        cv::resize(scale.img, scale.img, cv::Size(640, 480));
    }
    
    // OpenCV-Fenster erstellen und Mauscallback registrieren.
    cv::namedWindow(scale.name);
    cv::setMouseCallback(scale.name, onMouse, &scale);
    
    cv::putText(scale.img, "Tasten: 's' Speichern, 'r' Reset, 'q' Quit", 
                   cv::Point(10, scale.img.rows - 40), 
                   cv::FONT_HERSHEY_SIMPLEX, 0.75, cv::Scalar(255, 255, 0), 2);    
    cv::imshow(scale.name, scale.img);
    

    // Wartet dauerhaft auf Tasteneingaben, bis der Benutzer das Programm beendet.
    while (true) {
        int key = cv::waitKey(0) & 0xFF;
        
         // Speichern ist nur möglich, wenn genau zwei Punkte gesetzt wurden.
        if (key == 's' && scale.count == 2) {

            // Öffnet eine JSON-Datei zum Speichern der Linienkoordinaten.
            cv::FileStorage file("scale_line.json", cv::FileStorage::WRITE);

            // Speichert die beiden Punkte als Array unter dem Schlüssel "scale".
            file << "scale" << "[";
            for (int i = 0; i < 2; i++) {
                file << "[";
                file << static_cast<int>(scale.scale_points[i].x);
                file << static_cast<int>(scale.scale_points[i].y);            
                file << "]";
            }
        file << "]";
        file.release();
        std::cout << "Punkte: " << scale.scale_points[0].x << ", " << scale.scale_points[0].y 
                         << " | " << scale.scale_points[1].x << ", " << scale.scale_points[1].y << std::endl;
        std::cout << "Koordinaten gespeichert" << std::endl;
        }

        
        else if (key == 'r') {
            // Zurücksetzen der Punktanzahl und der gespeicherten Koordinaten.
            scale.count = 0;
            scale.scale_points = {};

            // Originalbild erneut laden, damit Markierungen und Linie entfernt werden.
            scale.img = cv::imread(image_path);
            if (scale.img.rows != 480 || scale.img.cols != 640) {
                cv::resize(scale.img, scale.img, cv::Size(640, 480));
            }
            cv::putText(scale.img, "Tasten: 's' Speichern, 'r' Reset, 'q' Quit", 
                   cv::Point(10, scale.img.rows - 40), 
                   cv::FONT_HERSHEY_SIMPLEX, 0.75, cv::Scalar(255, 255, 0), 2);    
            cv::imshow(scale.name, scale.img);
        }
        else if (key == 'q' || key == 27) {
            cv::destroyAllWindows();
            return {};
        }
    }
    
    cv::destroyAllWindows();
    return scale.scale_points;
}

/**
 * @brief main - Einstiegspunkt des Programms.
 *
 * Die main-Funktion prüft, ob ein Bildpfad als Kommandozeilenargument übergeben wurde.
 * Anschließend wird getestet, ob der angegebene Pfad lesbar ist, und die interaktive
 * Kalibrierung über calibrate_line gestartet.
 *
 * @param argc Anzahl der übergebenen Kommandozeilenargumente.
 * @param argv Array der Kommandozeilenargumente; argv[1] sollte den Bildpfad enthalten.
 * @return int Gibt 0 bei normalem Programmende zurück, 1 bei fehlendem Bildpfad.
 */

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <image_path>" << std::endl;
        return 1;
    } 

    std::ifstream infile(argv[1]);
    if (!infile.good()){
        std::cerr << argv[1] << "Bildpfad wurde nicht gefunden" << std::endl;
    }
    
    // Startet die interaktive Linienkalibrierung für das angegebene Bild.
    std::array<cv::Point2f, 2> points = calibrate_line(argv[1]);
            
    return 0;
}