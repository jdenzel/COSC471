#include <chrono>
#include <iostream>
#include <opencv2/opencv.hpp>

std::vector<cv::Point2f> control_points;

void mouse_handler(int event, int x, int y, int flags, void *userdata) 
{
    if (event == cv::EVENT_LBUTTONDOWN && control_points.size() < 4) 
    {
        std::cout << "Left button of the mouse is clicked - position (" << x << ", "
        << y << ")" << '\n';
        control_points.emplace_back(x, y);
    }     
}

void naive_bezier(const std::vector<cv::Point2f> &points, cv::Mat &window) 
{
    auto &p_0 = points[0];
    auto &p_1 = points[1];
    auto &p_2 = points[2];
    auto &p_3 = points[3];

    for (double t = 0.0; t <= 1.0; t += 0.001) 
    {
        auto point = std::pow(1 - t, 3) * p_0 + 3 * t * std::pow(1 - t, 2) * p_1 +
                 3 * std::pow(t, 2) * (1 - t) * p_2 + std::pow(t, 3) * p_3;

        window.at<cv::Vec3b>(point.y, point.x)[2] = 255;
    }
}

cv::Point2f recursive_bezier(const std::vector<cv::Point2f> &control_points, float t) 
{

    if (control_points.empty()) {
        return cv::Point2f();
    } // returns Point2f if there are no control points

    std::vector<cv::Point2f> mid_points = control_points;
    // create an array copy of control points to modify. Cant change values of control_points directly

    for (int i = 1; i < mid_points.size(); ++i) {
        for (int j = 0; j < mid_points.size() - i; ++j) {
            mid_points[j] = (mid_points[j] * (1.0f - t)) + (mid_points[j + 1] * t);
        } // de Casteljaus algorithm. The for loop does the subdivision of each control point resulting in the x,y coordinate that will show the curve
    }

    return mid_points[0];

}

void bezier(const std::vector<cv::Point2f> &control_points, cv::Mat &window) 
{
    // TODO: Iterate through all t = 0 to t = 1 with small steps, and call de Casteljau's 
    // recursive Bezier algorithm.

    double t = 0.0f;

    while (t <= 1.0f) {
        cv::Point2f point = recursive_bezier(control_points, t);

        recursive_bezier(control_points, t); 
        // recursively call to run
        
        window.at<cv::Vec3b>(point.y, point.x)[1] = 255; 
        // BGR: Blue = [0] Green = [1] Red = [2]

        t+=0.0001f;
        // iterates in .0001 to create the line. incrementing by anything larger than this results in the line being separated 
    }
}

int main() 
{
    cv::Mat window = cv::Mat(700, 700, CV_8UC3, cv::Scalar(0));
    cv::cvtColor(window, window, cv::COLOR_BGR2RGB);
    cv::namedWindow("Bezier Curve", cv::WINDOW_AUTOSIZE);

    cv::setMouseCallback("Bezier Curve", mouse_handler, nullptr);

    int key = -1;
    while (key != 27) 
    {
        for (auto &point : control_points) 
        {
            cv::circle(window, point, 3, {255, 255, 255}, 3);
        }

        if (control_points.size() == 4) 
        {
            naive_bezier(control_points, window);
            bezier(control_points, window);

            cv::imshow("Bezier Curve", window);
            cv::imwrite("my_bezier_curve.png", window);
            key = cv::waitKey(0);

            return 0;
        }

        cv::imshow("Bezier Curve", window);
        key = cv::waitKey(20);
    }

return 0;
}
