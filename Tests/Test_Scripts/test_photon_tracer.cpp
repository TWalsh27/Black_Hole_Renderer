#include "../../Classes/Physics_Classes/Photon_Tracer.h"
#include <iostream>
#include <string>
#include <vector>

#define TEST_PASS 0
#define TEST_FAIL 1

struct PhotonTracerTestCase {
    std::string name;
    Vec3 origin;
    Vec3 direction;
    double mass;
    double step_size;
    double escape_radius;
    int max_steps;
    Photon_Status expected_status;
};

std::string photon_status_to_string(const Photon_Status status) {
    switch (status) {
        case Photon_Status::CAPTURED:
            return "CAPTURED";
        case Photon_Status::ESCAPED:
            return "ESCAPED";
        case Photon_Status::UNRESOLVED:
            return "UNRESOLVED";
        case Photon_Status::INVALID:
            return "INVALID";
        case Photon_Status::ACTIVE:
            return "ACTIVE";
    }

    return "UNKNOWN";
}

bool run_test_case(const PhotonTracerTestCase& test_case) {
    const Ray ray(test_case.origin, test_case.direction);

    const Photon_Status actual_status = trace_photon(
        ray,
        test_case.mass,
        test_case.step_size,
        test_case.escape_radius,
        test_case.max_steps
    );

    const bool passed = actual_status == test_case.expected_status;

    std::cout << "[" << (passed ? "PASS" : "FAIL") << "] "
              << test_case.name
              << " | expected: " << photon_status_to_string(test_case.expected_status)
              << ", actual: " << photon_status_to_string(actual_status)
              << std::endl;

    return passed;
}

int main() {
    const Vec3 default_origin(10, 0, 0);
    constexpr double default_mass = 1.00;
    constexpr double default_step_size = 0.01;
    constexpr double default_escape_radius = 100.00;
    constexpr int default_max_steps = 10000;

    const std::vector<PhotonTracerTestCase> test_cases = {
        // Test set 1: Radial photons
        {
            "1.1 Inward radial photon is captured",
            default_origin,
            Vec3(-1, 0, 0),
            default_mass,
            default_step_size,
            default_escape_radius,
            default_max_steps,
            Photon_Status::CAPTURED
        },
        {
            "1.2 Outward radial photon escapes",
            default_origin,
            Vec3(1, 0, 0),
            default_mass,
            default_step_size,
            default_escape_radius,
            default_max_steps,
            Photon_Status::ESCAPED
        },
        {
            "1.3 Faster inward radial photon is captured",
            default_origin,
            Vec3(-5, 0, 0),
            default_mass,
            default_step_size,
            default_escape_radius,
            default_max_steps,
            Photon_Status::CAPTURED
        },
        {
            "1.4 Faster outward radial photon escapes",
            default_origin,
            Vec3(5, 0, 0),
            default_mass,
            default_step_size,
            default_escape_radius,
            default_max_steps,
            Photon_Status::ESCAPED
        },
        {
            "1.5 Inward radial photon escapes in flat spacetime",
            default_origin,
            Vec3(-1, 0, 0),
            0.00,
            default_step_size,
            default_escape_radius,
            default_max_steps,
            Photon_Status::ESCAPED
        },

        // Test set 2: Non-radial photons
        {
            "2.1 Non-radial inward photon is captured",
            default_origin,
            Vec3(-1, 0.2, 0),
            default_mass,
            default_step_size,
            default_escape_radius,
            default_max_steps,
            Photon_Status::CAPTURED
        },
        {
            "2.2 Non-radial photon escapes",
            default_origin,
            Vec3(-1, 1, 0),
            default_mass,
            default_step_size,
            default_escape_radius,
            default_max_steps,
            Photon_Status::ESCAPED
        },
        {
            "2.3 Outward non-radial photon escapes",
            default_origin,
            Vec3(1, 0.2, 0),
            default_mass,
            default_step_size,
            default_escape_radius,
            default_max_steps,
            Photon_Status::ESCAPED
        },
        {
            "2.4 Near-critical inward photon is captured",
            default_origin,
            Vec3(-1, 0.5, 0),
            default_mass,
            default_step_size,
            default_escape_radius,
            default_max_steps,
            Photon_Status::CAPTURED
        },
        {
            "2.5 Near-critical inward photon escapes",
            default_origin,
            Vec3(-1, 0.6, 0),
            default_mass,
            default_step_size,
            default_escape_radius,
            default_max_steps,
            Photon_Status::ESCAPED
        },
        {
            "2.6 Tangential photon escapes",
            default_origin,
            Vec3(0, 1, 0),
            default_mass,
            default_step_size,
            default_escape_radius,
            default_max_steps,
            Photon_Status::ESCAPED
        },
        {
            "2.7 Out-of-plane inward photon is captured",
            default_origin,
            Vec3(-1, 0, 0.5),
            default_mass,
            default_step_size,
            default_escape_radius,
            default_max_steps,
            Photon_Status::CAPTURED
        },
        {
            "2.8 Scaled non-radial photon escapes",
            default_origin,
            Vec3(-10, 10, 0),
            default_mass,
            default_step_size,
            default_escape_radius,
            default_max_steps,
            Photon_Status::ESCAPED
        },

        // Test set 3: Near-critical photons
        {
            "3.1 Near-critical photon is captured",
            default_origin,
            Vec3(-1, 0.52, 0),
            default_mass,
            default_step_size,
            default_escape_radius,
            default_max_steps,
            Photon_Status::CAPTURED
        },
        {
            "3.2 Near-critical photon is still captured",
            default_origin,
            Vec3(-1, 0.524, 0),
            default_mass,
            default_step_size,
            default_escape_radius,
            default_max_steps,
            Photon_Status::CAPTURED
        },
        {
            "3.3 Near-critical photon escapes",
            default_origin,
            Vec3(-1, 0.526, 0),
            default_mass,
            default_step_size,
            default_escape_radius,
            default_max_steps,
            Photon_Status::ESCAPED
        },

        // Test set 4: Validation and termination
        {
            "4.1 Photon starting inside event horizon is invalid",
            Vec3(1, 0, 0),
            Vec3(-1, 0, 0),
            default_mass,
            default_step_size,
            default_escape_radius,
            default_max_steps,
            Photon_Status::INVALID
        },
        {
            "4.2 Photon starting on event horizon is invalid",
            Vec3(2, 0, 0),
            Vec3(-1, 0, 0),
            default_mass,
            default_step_size,
            default_escape_radius,
            default_max_steps,
            Photon_Status::INVALID
        },
        {
            "4.3 Zero direction vector is invalid",
            default_origin,
            Vec3(0, 0, 0),
            default_mass,
            default_step_size,
            default_escape_radius,
            default_max_steps,
            Photon_Status::INVALID
        },
        {
            "4.4 Negative mass is invalid",
            default_origin,
            Vec3(-1, 1, 0),
            -1.00,
            default_step_size,
            default_escape_radius,
            default_max_steps,
            Photon_Status::INVALID
        },
        {
            "4.5 Zero step size is invalid",
            default_origin,
            Vec3(-1, 1, 0),
            default_mass,
            0.00,
            default_escape_radius,
            default_max_steps,
            Photon_Status::INVALID
        },
        {
            "4.6 Escape radius inside photon sphere is invalid",
            default_origin,
            Vec3(-1, 1, 0),
            default_mass,
            default_step_size,
            10.00,
            default_max_steps,
            Photon_Status::INVALID
        },
        {
            "4.7 Zero maximum steps is invalid",
            default_origin,
            Vec3(-1, 1, 0),
            default_mass,
            default_step_size,
            default_escape_radius,
            0,
            Photon_Status::INVALID
        },
        {
            "4.8 Photon is unresolved when maximum steps are too low",
            default_origin,
            Vec3(-1, 1, 0),
            default_mass,
            default_step_size,
            default_escape_radius,
            10,
            Photon_Status::UNRESOLVED
        }
    };

    bool all_tests_passed = true;

    for (const PhotonTracerTestCase& test_case : test_cases) {
        all_tests_passed = run_test_case(test_case) && all_tests_passed;
    }

    if (!all_tests_passed) {
        std::cout << "Photon tracer tests failed." << std::endl;
        return TEST_FAIL;
    }

    std::cout << "All photon tracer tests passed." << std::endl;
    return TEST_PASS;
}