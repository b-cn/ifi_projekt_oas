#include <opencv2/opencv.hpp>
#include <array>
#include <iostream>
#include <fstream>

struct ScaleData {
    std::array<cv::Point2f, 2> scale_points{};
    int count = 0;
    cv::Mat img;
    std::string name = "Klicke Anfangs- und Endpunkt der Linie";
};

float line_y_at_x(float x, cv::Point2f p1, cv::Point2f p2) {
    float slope = (p2.y - p1.y) / (p2.x - p1.x);
    return p1.y + slope * (x - p1.x);
}

void onMouse(int event, int x, int y, int, void* userdata) {
    ScaleData* scale = static_cast<ScaleData*>(userdata);
    if (event != cv::EVENT_LBUTTONDOWN || scale->count >= 2) return;
    
    scale->scale_points[scale->count++] = cv::Point2f(x, y);
    cv::circle(scale->img, cv::Point(x, y), 6, cv::Scalar(0, 255, 255), -1);
    
    if (scale->count == 2) {
        cv::Mat display = scale->img.clone();
        int h = display.rows, w = display.cols;
        
        float x_start = 0;
        float x_end = w;
        float y_start = line_y_at_x(x_start, scale->scale_points[0], scale->scale_points[1]);
        float y_end = line_y_at_x(x_end, scale->scale_points[0], scale->scale_points[1]);
        
        cv::line(display, cv::Point(0, (int)y_start), cv::Point(w, (int)y_end), cv::Scalar(0, 0, 255), 2);
        
        scale->img = display.clone();
    }
    cv::imshow(scale->name, scale->img);
}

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
    
    cv::namedWindow(scale.name);
    cv::setMouseCallback(scale.name, onMouse, &scale);
    
    cv::putText(scale.img, "Tasten: 's' Speichern, 'r' Reset, 'q' Quit", 
                   cv::Point(10, scale.img.rows - 40), 
                   cv::FONT_HERSHEY_SIMPLEX, 0.75, cv::Scalar(255, 255, 0), 2);    
    cv::imshow(scale.name, scale.img);
    
    while (true) {
        int key = cv::waitKey(0) & 0xFF;
        
        if (key == 's' && scale.count == 2) {
            cv::FileStorage file("scale_line.json", cv::FileStorage::WRITE);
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
            scale.count = 0;
            scale.scale_points = {};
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

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <image_path>" << std::endl;
        return 1;
    } 

    std::ifstream infile(argv[1]);
    if (!infile.good()){
        std::cerr << argv[1] << "Bildpfad wurde nicht gefunden" << std::endl;
    }
    
    std::array<cv::Point2f, 2> points = calibrate_line(argv[1]);
            
    return 0;
}