#include "../../Classes/Renderer_Classes/Camera.h"
#include "../../Classes/Renderer_Classes/Ray.h"
#include <iostream>
#include <cmath>

#define TEST_FAIL 1
#define TEST_PASS 0
#define ORIGIN Vec3(0,0,0)

[[nodiscard]] bool vectors_are_equal(const Vec3& a, const Vec3& b, const double tolerance) {
    return std::abs(a.get_x() - b.get_x()) <= tolerance &&
           std::abs(a.get_y() - b.get_y()) <= tolerance &&
           std::abs(a.get_z() - b.get_z()) <= tolerance;
}

int main() {
    //config
    Vec3 position(10,0,0);
    Vec3 target = position;
    Vec3 world_up(0,0,1);
    double focal_length = 90.00;
    int width = 200;
    int height = 150;
    double FOV = 90.00;
    constexpr double tolerance = 1e-10;

    try {
        Camera camera(position, width, height, focal_length, FOV, world_up, target);
    }

    catch (const std::invalid_argument& err) {
        std::cout << "Target: <" << target.get_x() << ", " << target.get_y() << ", " << target.get_z() << ">" << std::endl;
        std::cout << "Position: <" << position.get_x() << ", " << position.get_y() << ", " << position.get_z() << ">" << std::endl;
        std::cout << "Error, target == position." << std::endl;
        return TEST_PASS;
    }

    std::cout << "Target: <" << target.get_x() << ", " << target.get_y() << ", " << target.get_z() << ">" << std::endl;
    std::cout << "Position: <" << position.get_x() << ", " << position.get_y() << ", " << position.get_z() << ">" << std::endl;

    return TEST_FAIL;
}