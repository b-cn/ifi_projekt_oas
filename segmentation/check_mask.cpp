#include "mask_utils.h"
#include <vector>
#include <algorithm>

//Konvertiert flaches C-Array zu cv::Mat
cv::Mat array_to_mat(const unsigned char* data, int rows, int cols) {
    return cv::Mat(rows, cols, CV_8UC1, const_cast<unsigned char*>(data));
}

LineCheckResult check_mask_vs_line(const cv::Mat& mask, cv::Point p1, cv::Point p2) {
    cv::Mat mask_bool;
    mask.convertTo(mask_bool, CV_8UC1);

    //alle true-werte extrahieren, um nur die maske zu haben
    std::vector<cv::Point> points;
    cv::findNonZero(mask_bool, points);

    if (points.empty()) {
        return {0, 0, 0.0f, false, false};
    }

    //x und y Werte in separate vektoren extrahieren
    std::vector<int> xs, ys;
    for (const auto& p : points) {
        xs.push_back(p.x);
        ys.push_back(p.y);
    }

    //untere 50%
    int y_min = *std::min_element(ys.begin(), ys.end());
    int y_max = *std::max_element(ys.begin(), ys.end());
    int mid_y = y_min + static_cast<int>((y_max - y_min) * 0.5);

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

    //für jeden x-wert den zugehörigen y-Wert der waagenlinie berechnen und speichern
    float slope = static_cast<float>(p2.y - p1.y) / (p2.x - p1.x);
    std::vector<float> line_ys(xs_bottom.size());
    for (size_t i = 0; i < xs_bottom.size(); i++) {
        line_ys[i] = p1.y + slope * (xs_bottom[i] - p1.x);
    }

    //Pixel unter der Linie zählen
    int pixels_below = 0;
    for (size_t i = 0; i < ys_bottom.size(); i++) {
        if (ys_bottom[i] > line_ys[i]) {
            pixels_below++;
        }
    }

    //Summe von “masken-y > waagenlinien-y = True”-Werten durch die anzahl der pixel im unteren Bereich teilen
    float ratio_below = static_cast<float>(pixels_below) / xs_bottom.size();

    return {
        pixels_below,
        static_cast<int>(xs_bottom.size()),
        ratio_below,
        pixels_below > 0,
        ratio_below < 0.01f 
    };
}

//c-Schnittstelle für ctypes
extern "C" LineCheckResult check_mask_vs_line_c(
    const unsigned char* mask_data,
    int mask_rows,
    int mask_cols,
    int p1_x, int p1_y,
    int p2_x, int p2_y
) {
    cv::Mat mask = array_to_mat(mask_data, mask_rows, mask_cols);
    cv::Point p1(p1_x, p1_y);
    cv::Point p2(p2_x, p2_y);
    return check_mask_vs_line(mask, p1, p2); 
}