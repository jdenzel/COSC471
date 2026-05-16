// clang-format off
#include <iostream>
#include <opencv2/opencv.hpp>
#include "rasterizer.hpp"
#include "global.hpp"
#include "Triangle.hpp"

constexpr double MY_PI = 3.1415926;

float rad_convert = MY_PI / 180.0f; //  Multiply by degree to get radian conversion

Eigen::Matrix4f get_view_matrix(Eigen::Vector3f eye_pos)
{
    Eigen::Matrix4f view = Eigen::Matrix4f::Identity();

    Eigen::Matrix4f translate;
    translate << 1,0,0,-eye_pos[0],
                 0,1,0,-eye_pos[1],
                 0,0,1,-eye_pos[2],
                 0,0,0,1;

    view = translate*view;

    return view;
}

Eigen::Matrix4f get_model_matrix(float rotation_angle)
{
    Eigen::Matrix4f model = Eigen::Matrix4f::Identity();

    float x1 = cos(rotation_angle * rad_convert);
    float y1  = -sin(rotation_angle * rad_convert);
    float x2 = sin(rotation_angle * rad_convert);
    float y2 = cos (rotation_angle * rad_convert);

    model << 
        x1, y1, 0,  0,
        x2, y2, 0,  0,
        0,  0,  1,  0,
        0,  0,  0,  1;
        
    return model;
}

Eigen::Matrix4f get_projection_matrix(float eye_fov, float aspect_ratio, float zNear, float zFar)
{
    // TODO: Copy-paste your implementation from the previous assignment.
    Eigen::Matrix4f projection;

        // TODO: Implement this function
    // Create the projection matrix for the given parameters.
    // Then return it. 

    float fovY = eye_fov * rad_convert;
    float near = zNear;
    float far = zFar;
    float top =  near * tan(fovY / 2.0f); // tan(fovY / 2.0f) = top/near -> top = near * tan(fovY / 2.0f)
    float right =  top * aspect_ratio; // aspect_ratio = right/top -> right = top * aspect_ratio
    float bottom = -top;
    float left = -right;

    // scales to [1, 1]
    // example: if right = 5 and left = -5
    // then distance: right - left = (5 - (-5)) = 10
    // scale: 2 / 10 = .20
    // double check math -> left = .20 * -5 = -1 || right = .20 * 5 = 1
    // right = 1 and left = -1 -> [-1, 1]

    float length = 2.0f / (right - left);
    float height = 2.0f / (top - bottom);
    float width = 2.0f / (far - near);


    Eigen::Matrix4f Perspective; // perspective projection

    Perspective << near, 0,    0,   0,
                   0,    near, 0,   0,
                   0,    0,    near+far, -(near*far),
                   0,    0,    -1,   0; // -z value causing Y values to flip


    Eigen::Matrix4f Scale; // scale to [-1, 1]

    Scale << length, 0, 0, 0,
             0, height, 0, 0,
             0, 0, width,  0,
             0,    0,   0, 1;

    Eigen::Matrix4f Translate; // translate to origin

    Translate << 1, 0, 0, -(right+left)/2,
                 0, 1, 0, -(top+bottom)/2,
                 0, 0, 1, -(near+far)/2,
                 0, 0, 0, 1;

    Eigen::Matrix4f Orthographic_Proj = Scale * Translate;

    projection = Orthographic_Proj * Perspective;


    return projection;
}

int main(int argc, const char** argv)
{
    float angle = 0;
    bool command_line = false;
    std::string filename = "output.png";

    if (argc == 2)
    {
        command_line = true;
        filename = std::string(argv[1]);
    }

    rst::rasterizer r(700, 700);

    Eigen::Vector3f eye_pos = {0,0,5};


    std::vector<Eigen::Vector3f> pos // vector coordinates
            {
                    {2, 0, -2},
                    {0, 2, -2},
                    {-2, 0, -2},
                    {3.5, -1, -5},
                    {2.5, 1.5, -5},
                    {-1, 0.5, -5}
            };

    std::vector<Eigen::Vector3i> ind
            {
                    {0, 1, 2},
                    {3, 4, 5}
            };

    std::vector<Eigen::Vector3f> cols // colors
            {
                    {217.0, 238.0, 185.0}, // green
                    {217.0, 238.0, 185.0},
                    {217.0, 238.0, 185.0},
                    {185.0, 217.0, 238.0}, // blue
                    {185.0, 217.0, 238.0},
                    {185.0, 217.0, 238.0}
            };

    auto pos_id = r.load_positions(pos);
    auto ind_id = r.load_indices(ind);
    auto col_id = r.load_colors(cols);

    int key = 0;
    int frame_count = 0;

    if (command_line)
    {
        r.clear(rst::Buffers::Color | rst::Buffers::Depth);

        r.set_model(get_model_matrix(angle));
        r.set_view(get_view_matrix(eye_pos));
        r.set_projection(get_projection_matrix(45, 1, 0.1, 50));

        r.draw(pos_id, ind_id, col_id, rst::Primitive::Triangle);
        cv::Mat image(700, 700, CV_32FC3, r.frame_buffer().data());
        image.convertTo(image, CV_8UC3, 1.0f);
        cv::cvtColor(image, image, cv::COLOR_RGB2BGR);

        cv::imwrite(filename, image);

        return 0;
    }

    while(key != 27)
    {
        r.clear(rst::Buffers::Color | rst::Buffers::Depth);

        r.set_model(get_model_matrix(angle));
        r.set_view(get_view_matrix(eye_pos));
        r.set_projection(get_projection_matrix(45, 1, 0.1, 50));

        r.draw(pos_id, ind_id, col_id, rst::Primitive::Triangle);

        cv::Mat image(700, 700, CV_32FC3, r.frame_buffer().data());
        image.convertTo(image, CV_8UC3, 1.0f);
        cv::cvtColor(image, image, cv::COLOR_RGB2BGR);
        cv::imshow("image", image);
        key = cv::waitKey(10);

        std::cout << "frame count: " << frame_count++ << '\n';
    }

    return 0;
}
// clang-format on