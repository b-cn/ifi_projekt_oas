#pragma once
#include <opencv2/opencv.hpp>
/**
 * @file mask_utils.h
 * @brief Deklariert Funktionen zur Auswertung der Segmentierungsmaske relativ zur definierten Linie.
 *
 * Rückgabestruktur LineCheckResult wird definiert.
 * check_mask_vs_line_c stellt eine C-kompatible Schnittstelle bereit.
 * Diese Schnittstelle ist für den Export aus einer DLL vorgesehen und wird von mask_utils.py verwendet.
 */

/** @brief Enthält die Ergebnisse der Prüfung. */
typedef struct {
    int pixels_below_line;
    int total_bottom_pixels;
    float ratio_below;
    int any_below;
    int mostly_above;
} LineCheckResult;

/** @brief check_mask_vs_line - Prüft die Segmentierungsmaske gegen gegebene Linie
 * @param mask Segmentierungsmaske als OpenCV-Matrix
 * @param p1 1. Punkt der Vergleichslinie
 * @param p2 2. Punkt der Vergleichslinie
 * @return LineCheckResult Struktur mit den berechneten Kennwerten zur Lage der Maskenpixel relativ zur Linie
 */
LineCheckResult check_mask_vs_line(
    const cv::Mat& mask,
    cv::Point p1, 
    cv::Point p2);

extern "C" {
/** @brief Export der Ausgabe via C
 * @param mask_data Zeiger auf die Rohdaten der 8-Bit-Maske
 * @param mask_rows Anzahl der Zeilen der Maske
 * @param mask_cols Anzahl der Spalten der Maske
 * @param p1_x X-Koordinate des ersten Linienpunkts
 * @param p1_y Y-Koordinate des ersten Linienpunkts
 * @param p2_x X-Koordinate des zweiten Linienpunkts
 * @param p2_y Y-Koordinate des zweiten Linienpunkts
 * @return LineCheckResult Struktur mit den berechneten Kennwerten zur Lage der Maskenpixel relativ zur Linie
 */
__declspec(dllexport) LineCheckResult check_mask_vs_line_c(
        const unsigned char* mask_data,
        int mask_rows,
        int mask_cols,
        int p1_x, int p1_y,
        int p2_x, int p2_y
    );
}