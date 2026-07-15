#pragma once
#include <opencv2/opencv.hpp>

/**
 * @file mask_utils.h
 * @brief Deklariert Funktionen zur Auswertung einer Segmentierungsmaske relativ zu einer Linie.
 *
 * Diese Header-Datei definiert die Rückgabestruktur LineCheckResult und deklariert
 * Funktionen zur Auswertung einer Segmentierungsmaske im Verhältnis zu einer Linie im Bild.
 * Die Maske wird daraufhin geprüft, wie viele relevante Pixel unterhalb der durch zwei
 * Punkte definierten Linie liegen. Die C++-Funktion check_mask_vs_line arbeitet direkt
 * mit einer OpenCV-Matrix vom Typ cv::Mat und den Linienpunkten p1 und p2. Zusätzlich
 * stellt check_mask_vs_line_c eine C-kompatible Schnittstelle bereit, bei der die
 * Maskendaten als Rohdatenzeiger zusammen mit Zeilen- und Spaltenanzahl übergeben werden.
 * Diese Schnittstelle ist für den Export aus einer DLL vorgesehen und wird beispielsweise
 * von mask_utils.py verwendet.
 */

/**
 * @struct LineCheckResult
 * @brief Enthält die Ergebnisse der Prüfung einer Segmentierungsmaske relativ zu einer Linie.
 *
 * Die Struktur speichert sowohl absolute Pixelanzahlen als auch ein Verhältnis und zwei
 * boolesche Ergebnisindikatoren. Da die Struktur auch über eine C-Schnittstelle verwendet
 * werden kann, werden boolesche Werte hier als Integerwerte mit 0 oder 1 abgelegt.
 */

typedef struct {
    int pixels_below_line;
    int total_bottom_pixels;
    float ratio_below;
    int any_below;      // Gibt an, ob mindestens ein Pixel unterhalb der Linie liegt; boolescher Wert als int: 0 = nein, 1 = ja
    int mostly_above;   // Gibt an, ob der Großteil der Maske oberhalb der Linie liegt; boolescher Wert als int: 0 = nein, 1 = ja
} LineCheckResult;

//cpp funktion wird deklariert

/**
 * @brief check_mask_vs_line - Prüft eine Segmentierungsmaske gegen eine Linie.
 *
 * Die Funktion wertet eine übergebene OpenCV-Maske aus und prüft, wie viele relevante
 * Maskenpixel unterhalb einer Vergleichslinie liegen. Die Linie wird über die beiden
 * Punkte p1 und p2 definiert. Zurückgegeben wird eine LineCheckResult-Struktur mit
 * Pixelanzahlen, Verhältniswert und booleschen Ergebnisindikatoren.
 *
 * @param mask Eingabemaske als OpenCV-Matrix, typischerweise eine binäre Segmentierungsmaske.
 * @param p1 Erster Punkt der Vergleichslinie.
 * @param p2 Zweiter Punkt der Vergleichslinie.
 * @return LineCheckResult Struktur mit den berechneten Kennwerten zur Lage der Maskenpixel relativ zur Linie.
 */
LineCheckResult check_mask_vs_line(
    const cv::Mat& mask, 
    cv::Point p1, 
    cv::Point p2);

extern "C" {
//C-Schnittstelle für ctypes!

/**
 * @brief check_mask_vs_line_c - C-kompatible Exportvariante von check_mask_vs_line.
 *
 * Diese Funktion stellt eine C-Schnittstelle für die C++-Funktion
 * check_mask_vs_line bereit. Sie erhält keinen cv::Mat-Container,
 * sondern einen Zeiger auf die Masken-Rohdaten sowie die Dimensionen
 * der Maske. Die Vergleichslinie wird über zwei Punkte definiert,
 * deren Koordinaten einzeln übergeben werden. Durch extern "C" wird
 * C++-Namensmangling verhindert, und __declspec(dllexport) macht die
 * Funktion für den Zugriff aus einer Windows-DLL sichtbar, zum Beispiel
 * für die Verwendung mit ctypes in Python.
 *
 * @param mask_data Zeiger auf die Rohdaten der Maske, typischerweise eine 8-Bit-Maske.
 * @param mask_rows Anzahl der Zeilen der Maske.
 * @param mask_cols Anzahl der Spalten der Maske.
 * @param p1_x X-Koordinate des ersten Linienpunkts.
 * @param p1_y Y-Koordinate des ersten Linienpunkts.
 * @param p2_x X-Koordinate des zweiten Linienpunkts.
 * @param p2_y Y-Koordinate des zweiten Linienpunkts.
 * @return LineCheckResult Struktur mit den berechneten Kennwerten zur Lage der Maskenpixel relativ zur Linie.
 */
__declspec(dllexport) LineCheckResult check_mask_vs_line_c(
        const unsigned char* mask_data,
        int mask_rows,
        int mask_cols,
        int p1_x, int p1_y,
        int p2_x, int p2_y
    );
}
