#include "mask_utils.h"
#include <vector>
#include <algorithm>

/**
 * @file check_mask.cpp
 * @brief Implementiert Funktionen zur Prüfung einer Segmentierungsmaske relativ zu einer Linie.
 *
 * Diese Datei enthält die Implementierung der in mask_utils.h deklarierten Funktionen.
 * Eine binäre Segmentierungsmaske wird ausgewertet, indem zunächst alle gesetzten
 * Maskenpixel extrahiert werden. Anschließend wird nur der untere Bereich der Maske
 * betrachtet, um zu prüfen, wie viele dieser Pixel unterhalb einer durch zwei Punkte
 * definierten Referenzlinie liegen. Zusätzlich wird eine C-kompatible Schnittstelle
 * bereitgestellt, damit die Funktion bspw. aus Python über ctypes aufgerufen
 * werden kann.
 */

/**
 * @brief array_to_mat - Konvertiert ein flaches C-Array in eine OpenCV-Matrix.
 *
 * Diese Funktion erstellt aus einem eindimensionalen Array eine
 * cv::Mat-Matrix mit einem Kanal und 8-Bit-Pixelwerten. Die Funktion kopiert die
 * Daten nicht, sondern erzeugt eine OpenCV-Ansicht auf den übergebenen
 * Speicherbereich.
 *
 * @param data Zeiger auf die Maskendaten als flaches unsigned-char-Array.
 * @param rows Anzahl der Zeilen der Maske.
 * @param cols Anzahl der Spalten der Maske.
 * @return cv::Mat OpenCV-Matrix mit dem Format CV_8UC1.
 */

//Konvertiert flaches C-Array zu cv::Mat
cv::Mat array_to_mat(const unsigned char* data, int rows, int cols) {
    return cv::Mat(rows, cols, CV_8UC1, const_cast<unsigned char*>(data));
}

/**
 * @brief check_mask_vs_line - Prüft eine Segmentierungsmaske gegen eine durch zwei Punkte definierte Linie.
 *
 * Die Funktion extrahiert alle gesetzten Pixel aus der übergebenen Maske.
 * Anschließend wird anhand der y-Ausdehnung der Maske deren untere Hälfte bestimmt.
 * Nur diese unteren Maskenpixel werden für die eigentliche Linienprüfung verwendet.
 * Für jedes dieser Pixel wird der zugehörige y-Wert der Referenzlinie berechnet.
 * Liegt das Maskenpixel unterhalb dieser Linie, wird es als Pixel unter der Linie
 * gezählt. Das Ergebnis enthält die absolute Anzahl dieser Pixel, die Gesamtanzahl
 * der betrachteten unteren Maskenpixel, das Verhältnis beider Werte sowie zwei
 * boolesche Variablen als Integerwerte.
 *
 * @param mask Eingabemaske als OpenCV-Matrix, binäre Maske mit 0 für Hintergrund und >0 für Objektpixel.
 * @param p1 Erster Punkt der Referenzlinie.
 * @param p2 Zweiter Punkt der Referenzlinie.
 * @return LineCheckResult mit Pixelanzahlen, Verhältniswert und Ergebnisindikatoren.
 */

LineCheckResult check_mask_vs_line(const cv::Mat& mask, cv::Point p1, cv::Point p2) {
    cv::Mat mask_bool;
    mask.convertTo(mask_bool, CV_8UC1);

    // Extrahiert alle Pixelpositionen, deren Maskenwert ungleich 0 ist, um nur die Maske zu erhalten.
    std::vector<cv::Point> points;
    cv::findNonZero(mask_bool, points);

    if (points.empty()) {
        return {0, 0, 0.0f, false, false};
    }

    
    // x und y Werte in separate Vektoren extrahieren für die weitere Auswertung.
    std::vector<int> xs, ys;
    for (const auto& p : points) {
        xs.push_back(p.x);
        ys.push_back(p.y);
    }

    // Bestimmt die vertikale Ausdehnung der Maske und daraus die Grenze zu den unteren 50%.
    int y_min = *std::min_element(ys.begin(), ys.end());
    int y_max = *std::max_element(ys.begin(), ys.end());
    int mid_y = y_min + static_cast<int>((y_max - y_min) * 0.5);

    // Sammelt nur die Maskenpixel, die in der unteren Hälfte der Maske liegen.
    std::vector<int> xs_bottom, ys_bottom;
    for (size_t i = 0; i < xs.size(); i++) {
        if (ys[i] >= mid_y) {
            xs_bottom.push_back(xs[i]);
            ys_bottom.push_back(ys[i]);
        }
    }

    if (xs_bottom.empty()) {
        return {0, 0, 0.0f, false, false};
    }

    // Für jeden x-Wert den zugehörigen y-Wert der Referenzlinie berechnen und speichern.
    float slope = static_cast<float>(p2.y - p1.y) / (p2.x - p1.x);
    std::vector<float> line_ys(xs_bottom.size());
    for (size_t i = 0; i < xs_bottom.size(); i++) {
        line_ys[i] = p1.y + slope * (xs_bottom[i] - p1.x);
    }

    // Pixel unter der Linie zählen.
    int pixels_below = 0;
    for (size_t i = 0; i < ys_bottom.size(); i++) {
        if (ys_bottom[i] > line_ys[i]) {
            pixels_below++;
        }
    }

    // Berechnet den Anteil der Pixel unterhalb der Linie bezogen auf alle betrachteten unteren Maskenpixel:
    // Summe von “masken-y > waagenlinien-y = True”-Werten durch die Anzahl der Pixel im unteren Bereich dividieren.
    float ratio_below = static_cast<float>(pixels_below) / xs_bottom.size();

    // Gibt die berechneten Kennwerte zurück. mostly_above ist true, wenn weniger als 1 % der unteren Pixel unterhalb der Linie liegen.
    return {
        pixels_below,
        static_cast<int>(xs_bottom.size()),
        ratio_below,
        pixels_below > 0,
        ratio_below < 0.01f 
    };
}

/**
 * @brief check_mask_vs_line_c - C-kompatible Schnittstelle für den Aufruf der Maskenprüfung aus anderen Sprachen.
 *
 * Diese Funktion dient als Wrapper für check_mask_vs_line und ist für die Nutzung über
 * eine C-Schnittstelle vorgesehen, bspw. mit ctypes in Python. Da über ctypes
 * kein cv::Mat direkt übergeben wird, erhält die Funktion einen Zeiger auf die flachen
 * Maskendaten sowie die Dimensionen der Maske. Die beiden Punkte der Referenzlinie
 * werden über einzelne x- und y-Koordinaten übergeben und innerhalb der Funktion wieder
 * in cv::Point-Objekte umgewandelt.
 *
 * @param mask_data Zeiger auf die flachen Maskendaten.
 * @param mask_rows Anzahl der Zeilen der Maske.
 * @param mask_cols Anzahl der Spalten der Maske.
 * @param p1_x X-Koordinate des ersten Linienpunkts.
 * @param p1_y Y-Koordinate des ersten Linienpunkts.
 * @param p2_x X-Koordinate des zweiten Linienpunkts.
 * @param p2_y Y-Koordinate des zweiten Linienpunkts.
 * @return LineCheckResult Ergebnisstruktur mit den berechneten Kennwerten.
 */

//c-Schnittstelle für ctypes
extern "C" LineCheckResult check_mask_vs_line_c(
    const unsigned char* mask_data,
    int mask_rows,
    int mask_cols,
    int p1_x, int p1_y,
    int p2_x, int p2_y
) {
    // Wandelt die flachen C-Maskendaten in eine OpenCV-Matrix um.
    cv::Mat mask = array_to_mat(mask_data, mask_rows, mask_cols);

    // Erstellt OpenCV-Punkte aus den einzeln übergebenen Koordinaten.
    cv::Point p1(p1_x, p1_y);
    cv::Point p2(p2_x, p2_y);

     // Ruft die eigentliche C++-Implementierung auf und gibt deren Ergebnis zurück.
    return check_mask_vs_line(mask, p1, p2); 
}