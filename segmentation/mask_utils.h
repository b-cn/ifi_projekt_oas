#pragma once
#include <opencv2/opencv.hpp>

//ergebnis struct
typedef struct {
    int pixels_below_line;
    int total_bottom_pixels;
    float ratio_below;
    int any_below;      // bool als int (0/1)
    int mostly_above;    // bool als int (0/1)
} LineCheckResult;

//cpp funktion wird deklariert
LineCheckResult check_mask_vs_line(const cv::Mat& mask, cv::Point p1, cv::Point p2);

extern "C" {
//C-Schnittstelle für ctypes!
__declspec(dllexport) LineCheckResult check_mask_vs_line_c(
        const unsigned char* mask_data,
        int mask_rows,
        int mask_cols,
        int p1_x, int p1_y,
        int p2_x, int p2_y
    );
}
