#include "../../Classes/Renderer_Classes/Camera.h"
#include "../../Classes/Renderer_Classes/Ray.h"
#include <iostream>
#include <cmath>
#include <string>
#include <vector>

#define TEST_FAIL 1
#define TEST_PASS 0

[[nodiscard]] bool vectors_are_equal(const Vec3& a, const Vec3& b, const double tolerance) {
    return std::abs(a.get_x() - b.get_x()) <= tolerance &&
           std::abs(a.get_y() - b.get_y()) <= tolerance &&
           std::abs(a.get_z() - b.get_z()) <= tolerance;
}

void print_vector(const Vec3& vector) {
    std::cout << "<"
              << vector.get_x() << ", "
              << vector.get_y() << ", "
              << vector.get_z() << ">";
}

bool run_vector_test(
    const std::string& test_name,
    const Vec3& actual,
    const Vec3& expected,
    const double tolerance
) {
    const bool passed = vectors_are_equal(actual, expected, tolerance);

    std::cout << "[" << (passed ? "PASS" : "FAIL") << "] " << test_name;

    if (!passed) {
        std::cout << " | expected: ";
        print_vector(expected);
        std::cout << ", actual: ";
        print_vector(actual);
    }

    std::cout << std::endl;

    return passed;
}

bool run_exception_test() {
    const Vec3 position(10, 0, 0);
    const Vec3 target(10, 0, 0);
    const Vec3 world_up(0, 0, 1);

    constexpr double focal_length = 90.00;
    constexpr int width = 200;
    constexpr int height = 150;
    constexpr double fov = 90.00;

    try {
        Camera camera(position, width, height, focal_length, fov, world_up, target);
    }
    catch (const std::invalid_argument&) {
        std::cout << "[PASS] Position equal to target throws invalid_argument" << std::endl;
        return true;
    }

    std::cout << "[FAIL] Position equal to target throws invalid_argument" << std::endl;
    return false;
}

struct PixelDirectionTestCase {
    std::string name;
    double pixel_x;
    double pixel_y;
    Vec3 expected_direction;
};

int main() {
    const Vec3 position(10, 0, 0);
    const Vec3 target(0, 0, 0);
    const Vec3 world_up(0, 0, 1);

    constexpr double focal_length = 90.00;
    constexpr int width = 200;
    constexpr int height = 150;
    constexpr double fov = 90.00;

    // Expected direction values in the recorded test results are rounded to 6 decimals.
    constexpr double rounded_output_tolerance = 1e-5;
    constexpr double exact_tolerance = 1e-10;

    bool all_tests_passed = true;

    const Camera camera(position, width, height, focal_length, fov, world_up, target);

    // Test set 1: Camera basis vectors
    all_tests_passed = run_vector_test(
        "1.1 Forward vector",
        camera.get_forward(),
        Vec3(-1, 0, 0),
        exact_tolerance
    ) && all_tests_passed;

    all_tests_passed = run_vector_test(
        "1.2 Right vector",
        camera.get_right(),
        Vec3(0, 1, 0),
        exact_tolerance
    ) && all_tests_passed;

    all_tests_passed = run_vector_test(
        "1.3 True up vector",
        camera.get_true_up(),
        Vec3(0, 0, 1),
        exact_tolerance
    ) && all_tests_passed;

    // Test set 2: Pixel ray directions
    const std::vector<PixelDirectionTestCase> pixel_direction_tests = {
        {
            "2.1 Center pixel direction",
            100,
            75,
            Vec3(-1, 0, 0)
        },
        {
            "2.2 Top-center pixel direction",
            100,
            0,
            Vec3(-0.707107, 0, 0.707107)
        },
        {
            "2.3 Bottom-center pixel direction",
            100,
            150,
            Vec3(-0.707107, 0, -0.707107)
        },
        {
            "2.4 Left-center pixel direction",
            0,
            75,
            Vec3(-0.6, -0.8, 0)
        },
        {
            "2.5 Right-center pixel direction",
            200,
            75,
            Vec3(-0.6, 0.8, 0)
        },
        {
            "2.6 Top-left pixel direction",
            0,
            0,
            Vec3(-0.514496, -0.685994, 0.514496)
        },
        {
            "2.7 Bottom-right pixel direction",
            200,
            150,
            Vec3(-0.514496, 0.685994, -0.514496)
        }
    };

    for (const PixelDirectionTestCase& test_case : pixel_direction_tests) {
        const Ray ray = camera.get_ray_for_pixel(test_case.pixel_x, test_case.pixel_y);

        all_tests_passed = run_vector_test(
            test_case.name,
            ray.get_direction(),
            test_case.expected_direction,
            rounded_output_tolerance
        ) && all_tests_passed;
    }

    // Test set 3: Translation invariance
    const Camera translated_camera(
        Vec3(20, 10, -5),
        width,
        height,
        focal_length,
        fov,
        world_up,
        Vec3(10, 10, -5)
    );

    const Ray original_corner_ray = camera.get_ray_for_pixel(0, 0);
    const Ray translated_corner_ray = translated_camera.get_ray_for_pixel(0, 0);

    all_tests_passed = run_vector_test(
        "3.1 Translation invariance for top-left pixel direction",
        translated_corner_ray.get_direction(),
        original_corner_ray.get_direction(),
        exact_tolerance
    ) && all_tests_passed;

    all_tests_passed = run_vector_test(
        "3.2 Translation invariance matches expected recorded direction",
        translated_corner_ray.get_direction(),
        Vec3(-0.514496, -0.685994, 0.514496),
        rounded_output_tolerance
    ) && all_tests_passed;

    // Test set 4: Error handling
    all_tests_passed = run_exception_test() && all_tests_passed;

    if (!all_tests_passed) {
        std::cout << "Camera tests failed." << std::endl;
        return TEST_FAIL;
    }

    std::cout << "All camera tests passed." << std::endl;
    return TEST_PASS;
}