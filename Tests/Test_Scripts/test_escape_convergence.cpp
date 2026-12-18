#include "../../Classes/Physics_Classes/Photon_Tracer.h"
#include <iostream>
#include <iomanip>
#include <cmath>
#include <optional>
#include <string>
#include <vector>

constexpr int TEST_PASS = 0;
constexpr int TEST_FAIL = 1;

void print_vector(const Vec3& vector) {
    std::cout << "("
              << vector.get_x() << ", "
              << vector.get_y() << ", "
              << vector.get_z() << ")";
}

bool test_escape_radius_convergence() {
    const Vec3 origin(10, 0, 0);
    const Vec3 direction(-1, 1, 0);
    const Ray ray(origin, direction);

    constexpr double mass = 0.0;
    constexpr double step_size = 0.0001;
    constexpr int max_steps = 100000;

    constexpr double expected_order = 3.0;
    constexpr double order_tolerance = 0.1;

    constexpr double expected_order_lower = expected_order - order_tolerance;
    constexpr double expected_order_upper = expected_order + order_tolerance;

    const Vec3 expected_direction = direction.normalize();

    std::vector<double> error_vector;

    const std::vector<double> escape_radii = {
        100.0, 200.0, 400.0, 800.0, 1600.0
    };

    for (std::size_t i = 0; i < escape_radii.size(); ++i) {
        Photon_Data data = trace_photon(ray, mass, step_size, escape_radii[i], max_steps);
        if (data.status != Photon_Status::ESCAPED) return false;
        if (!data.escape_direction) return false;
        const double error = (data.escape_direction.value() - expected_direction).get_length();
        error_vector.push_back(error);
        std::cout << "Escape radius: " << escape_radii[i] << std::endl;
        std::cout << "Error: " << error << std::endl;
    }

    for (std::size_t i = 1; i < error_vector.size(); ++i) {
        const double previous_error = error_vector[i - 1];
        const double current_error = error_vector[i];

        const double observed_order =
            std::log2(previous_error / current_error);

        std::cout << "Radius " << escape_radii[i - 1]
                  << " -> " << escape_radii[i]
                  << " | Observed order: "
                  << observed_order << '\n';

        // Compare the observed order and ensure it lay within the expected interval
        if (expected_order_lower > observed_order || observed_order > expected_order_upper)
            return false;
    }

    return true;
}


struct Deflection_Test_Case {
    std::string name;
    Ray ray;
    Vec3 expected_direction;
    double tolerance;
};

bool test_schwarzschild_deflection() {
    const Vec3 origin(10, 0, 0);

    constexpr double mass = 1.0;
    constexpr double step_size = 0.0001;
    constexpr double escape_radius = 1600.0;
    constexpr int max_steps = 200000;

    const std::vector<Deflection_Test_Case> tests = {
        {
            "1.1 Outward photon",
            Ray(origin, Vec3(1, 1, 0)),
            Vec3(
                0.6339069000742515,
                0.7734093625230126,
                0.0
            ),
            1e-7
        },
        {
            "1.2 Nearly radial outward photon",
            Ray(origin, Vec3(1, 0.2, 0)),
            Vec3(
                0.9757258498141189,
                0.21899558444068123,
                0.0
            ),
            1e-7
        },
        {
            "1.3 Inward photon with turning point",
            Ray(origin, Vec3(-1, 1, 0)),
            Vec3(
                -0.9999810678288756,
                 0.006153371744135131,
                 0.0
            ),
            1e-7
        },
        {
            "1.4 Strong gravitational deflection",
            Ray(origin, Vec3(-1, 0.6, 0)),
            Vec3(
                -0.15344845331326323,
                -0.9881566536616384,
                 0.0
            ),
            1e-7
        },
        {
            "1.5 Near-critical escaping photon",
            Ray(origin, Vec3(-1, 0.526, 0)),
            Vec3(
                -0.6838462307890156,
                 0.7296261595061243,
                 0.0
            ),
            1e-7
        },
        {
            "1.6 Rotated orbital plane",
            Ray(origin, Vec3(-1, 0, 1)),
            Vec3(
                -0.9999810678288756,
                 0.0,
                 0.006153371744135131
            ),
            1e-7
        }
    };

    bool all_tests_passed = true;

    for (const auto& test : tests) {
        const Photon_Data data = trace_photon(
            test.ray,
            mass,
            step_size,
            escape_radius,
            max_steps
        );

        if (data.status != Photon_Status::ESCAPED ||
            !data.escape_direction.has_value()) {
            std::cout << "[FAIL] " << test.name
                      << " | Invalid escape result\n";

            all_tests_passed = false;
            continue;
        }

        const Vec3 actual = data.escape_direction.value();

        const double error =
            (actual - test.expected_direction).get_length();

        const double norm_error =
            std::abs(actual.get_length() - 1.0);

        const bool passed =
            std::isfinite(error) &&
            std::isfinite(norm_error) &&
            error <= test.tolerance &&
            norm_error <= 1e-10;

        std::cout << (passed ? "[PASS] " : "[FAIL] ")
                  << test.name << '\n';

        std::cout << "Expected Direction: ";
        print_vector(test.expected_direction);
        std::cout << '\n';

        std::cout << "Actual Direction: ";
        print_vector(actual);
        std::cout << '\n';

        std::cout << "Direction Error: " << error << '\n';
        std::cout << "Norm Error: " << norm_error << "\n\n";

        all_tests_passed = passed && all_tests_passed;
    }

    return all_tests_passed;
}


bool test_step_size_convergence() {
    const Vec3 origin(10, 0, 0);
    const Vec3 direction(-1, 0.526, 0);
    const Ray ray(origin, direction);

    const Vec3 expected_direction(
        -0.6838462307890156,
         0.7296261595061243,
         0.0
    );

    constexpr double mass = 1.0;
    constexpr double escape_radius = 1600.0;
    constexpr int max_steps = 200000;
    constexpr double final_tolerance = 1e-7;

    const std::vector<double> step_sizes = {
        0.08,
        0.04,
        0.02,
        0.01
    };

    std::vector<double> errors;

    bool all_tests_passed = true;

    std::cout << "\nStep-Size Refinement Tests\n\n";

    for (const double step_size : step_sizes) {
        const Photon_Data data = trace_photon(
            ray,
            mass,
            step_size,
            escape_radius,
            max_steps
        );

        if (data.status != Photon_Status::ESCAPED ||
            !data.escape_direction.has_value()) {
            std::cout << "[FAIL] Invalid escape result"
                      << " | Step size: " << step_size
                      << '\n';

            return false;
        }

        const double error =
            (data.escape_direction.value()
             - expected_direction).get_length();

        if (!std::isfinite(error)) {
            std::cout << "[FAIL] Non-finite error\n";
            return false;
        }

        errors.push_back(error);

        std::cout << "Step Size: " << step_size << '\n';
        std::cout << "Error: " << error << "\n\n";
    }

    for (std::size_t i = 1; i < errors.size(); ++i) {
        const bool improved = errors[i] < errors[i - 1];

        std::cout << (improved ? "[PASS] " : "[FAIL] ")
                  << "Refinement from "
                  << step_sizes[i - 1] << " to "
                  << step_sizes[i];

        if (errors[i] > 0.0 && errors[i - 1] > 0.0) {
            const double observed_order =
                std::log2(errors[i - 1] / errors[i]);

            std::cout << " | Observed order: "
                      << observed_order;
        }

        std::cout << '\n';

        all_tests_passed = improved && all_tests_passed;
    }

    const bool final_accuracy_passed =
        errors.back() <= final_tolerance;

    const bool improvement_passed =
        errors.back() <= errors.front() / 100.0;

    std::cout
        << (final_accuracy_passed ? "[PASS] " : "[FAIL] ")
        << "Final direction accuracy\n";

    std::cout
        << (improvement_passed ? "[PASS] " : "[FAIL] ")
        << "At least 100x total error reduction\n";

    return all_tests_passed &&
           final_accuracy_passed &&
           improvement_passed;
}


int main() {
    std::cout << std::setprecision(16);

    const bool radius_passed =
        test_escape_radius_convergence();

    const bool deflection_passed =
        test_schwarzschild_deflection();

    const bool step_size_passed =
        test_step_size_convergence();

    std::cout << "\n==============================\n";
    std::cout << "Numerical Validation Summary\n";
    std::cout << "==============================\n";

    std::cout << (radius_passed ? "[PASS] " : "[FAIL] ")
              << "Escape-radius convergence\n";

    std::cout << (deflection_passed ? "[PASS] " : "[FAIL] ")
              << "Schwarzschild deflection\n";

    std::cout << (step_size_passed ? "[PASS] " : "[FAIL] ")
              << "Step-size refinement\n";

    const bool all_tests_passed =
        radius_passed &&
        deflection_passed &&
        step_size_passed;

    std::cout << "\n"
              << (all_tests_passed
                  ? "All numerical validation tests passed."
                  : "Numerical validation tests failed.")
              << '\n';

    return all_tests_passed ? 0 : 1;
}
