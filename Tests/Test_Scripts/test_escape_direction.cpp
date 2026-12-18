#include "../../Classes/Physics_Classes/Photon_Tracer.h"
#include <iostream>
#include <iomanip>
#include <cmath>
#include <optional>
#include <string>
#include <vector>

constexpr int TEST_PASS = 0;
constexpr int TEST_FAIL = 1;

constexpr double COMPONENT_TOLERANCE = 1e-6;
constexpr double MAGNITUDE_TOLERANCE = 1e-10;
constexpr double FLAT_SPACETIME_TOLERANCE = 5e-4;

struct Escape_Test_Case {
    std::string name;
    Ray ray;
    double mass;
    Photon_Status expected_status;
    std::optional<Vec3> expected_direction;
    double component_tolerance = COMPONENT_TOLERANCE;
};

bool compare_vectors(const Vec3& actual,
                     const Vec3& expected,
                     double tolerance) {
    return std::abs(actual.get_x() - expected.get_x())
               <= tolerance
        && std::abs(actual.get_y() - expected.get_y())
               <= tolerance
        && std::abs(actual.get_z() - expected.get_z())
               <= tolerance;
}

void print_vector(const Vec3& vector) {
    std::cout << "("
              << vector.get_x() << ", "
              << vector.get_y() << ", "
              << vector.get_z() << ")";
}

bool run_test(const Escape_Test_Case& test) {
    constexpr double step_size = 0.01;
    constexpr double escape_radius = 100.0;
    constexpr int max_steps = 10000;

    const Photon_Data result = trace_photon(
        test.ray,
        test.mass,
        step_size,
        escape_radius,
        max_steps
    );

    bool passed = true;

    // Verify photon status.
    if (result.status != test.expected_status) {
        std::cout << "  Incorrect photon status.\n";
        passed = false;
    }

    // Verify whether an escape direction exists.
    if (result.escape_direction.has_value()
        != test.expected_direction.has_value()) {
        std::cout << "  Incorrect optional state.\n";
        passed = false;
    }

    // Verify direction components and magnitude.
    if (result.escape_direction.has_value()) {
        const Vec3& actual = result.escape_direction.value();

        if (!std::isfinite(actual.get_x())
            || !std::isfinite(actual.get_y())
            || !std::isfinite(actual.get_z())) {
            std::cout << "  Non-finite direction components.\n";
            passed = false;
        }

        if (test.expected_direction.has_value()) {
            const Vec3& expected =
                test.expected_direction.value();

            if (!compare_vectors(
                    actual,
                    expected,
                    test.component_tolerance)) {

                std::cout << "  Expected: ";
                print_vector(expected);

                std::cout << "\n  Actual:   ";
                print_vector(actual);

                std::cout << "\n  Vector error: "
                          << (actual - expected).get_length();

                std::cout << "\n  Component tolerance: "
                          << test.component_tolerance << '\n';

                passed = false;
            }
        }

        const double magnitude = actual.get_length();

        if (!std::isfinite(magnitude)
            || std::abs(magnitude - 1.0)
                > MAGNITUDE_TOLERANCE) {
            std::cout << "  Invalid direction magnitude: "
                      << magnitude << '\n';

            passed = false;
        }
    }

    std::cout << (passed ? "[PASS] " : "[FAIL] ")
              << test.name << '\n';

    // Report analytical flat-spacetime errors.
    if (test.mass == 0.0
        && result.escape_direction.has_value()
        && test.expected_direction.has_value()) {

        const double error =
            (result.escape_direction.value()
            - test.expected_direction.value()).get_length();

        std::cout << "  Direction error: "
                  << error << '\n';
    }

    return passed;
}

int main() {
    std::cout << std::setprecision(16);

    const Vec3 origin(10, 0, 0);

    // Previously recorded finite-radius orbital state.
    constexpr double final_u = 0.00953347;
    constexpr double final_v = -0.126138;
    constexpr double final_angle = 3.06;

    // Approximate asymptotic escape angle.
    constexpr double escape_angle =
        final_angle - final_u / final_v;

    const double c = std::cos(escape_angle);
    const double s = std::sin(escape_angle);

    const std::vector<Escape_Test_Case> tests = {

        // 1. Flat spacetime radial photons.

        {
            "1.1 Flat spacetime inward radial photon",
            Ray(origin, Vec3(-1, 0, 0)),
            0.0,
            Photon_Status::ESCAPED,
            Vec3(-1, 0, 0)
        },
        {
            "1.2 Flat spacetime outward radial photon",
            Ray(origin, Vec3(1, 0, 0)),
            0.0,
            Photon_Status::ESCAPED,
            Vec3(1, 0, 0)
        },
        {
            "1.3 Flat spacetime non-normalized radial photon",
            Ray(origin, Vec3(-5, 0, 0)),
            0.0,
            Photon_Status::ESCAPED,
            Vec3(-1, 0, 0)
        },

        // 2. Schwarzschild radial photons.

        {
            "2.1 Schwarzschild outward radial photon",
            Ray(origin, Vec3(1, 0, 0)),
            1.0,
            Photon_Status::ESCAPED,
            Vec3(1, 0, 0)
        },
        {
            "2.2 Schwarzschild inward radial photon",
            Ray(origin, Vec3(-1, 0, 0)),
            1.0,
            Photon_Status::CAPTURED,
            std::nullopt
        },

        // 3. Approximate asymptotic direction reconstruction.

        {
            "3.1 Nonradial escape in XY plane",
            Ray(origin, Vec3(-1, 1, 0)),
            1.0,
            Photon_Status::ESCAPED,
            Vec3(c, s, 0)
        },
        {
            "3.2 Nonradial escape in XZ plane",
            Ray(origin, Vec3(-1, 0, 1)),
            1.0,
            Photon_Status::ESCAPED,
            Vec3(c, 0, s)
        },
        {
            "3.3 Reflected escape in XY plane",
            Ray(origin, Vec3(-1, -1, 0)),
            1.0,
            Photon_Status::ESCAPED,
            Vec3(c, -s, 0)
        },
        {
            "3.4 Reflected escape in XZ plane",
            Ray(origin, Vec3(-1, 0, -1)),
            1.0,
            Photon_Status::ESCAPED,
            Vec3(c, 0, -s)
        },
        {
            "3.5 Non-normalized nonradial photon",
            Ray(origin, Vec3(-10, 10, 0)),
            1.0,
            Photon_Status::ESCAPED,
            Vec3(c, s, 0)
        },

        // 4. Photons without valid escape directions.

        {
            "4.1 Captured nonradial photon",
            Ray(origin, Vec3(-1, 0.2, 0)),
            1.0,
            Photon_Status::CAPTURED,
            std::nullopt
        },
        {
            "4.2 Invalid zero-length direction",
            Ray(origin, Vec3(0, 0, 0)),
            1.0,
            Photon_Status::INVALID,
            std::nullopt
        },
        {
            "4.3 Invalid negative mass",
            Ray(origin, Vec3(-1, 1, 0)),
            -1.0,
            Photon_Status::INVALID,
            std::nullopt
        },
        {
            "4.4 Invalid origin inside event horizon",
            Ray(Vec3(1, 0, 0), Vec3(1, 0, 0)),
            1.0,
            Photon_Status::INVALID,
            std::nullopt
        },

        // 6. Analytical flat-spacetime validation.
        // Expected direction equals the original normalized ray.
        // A separate tolerance accounts for extrapolation error.

        {
            "6.1 Flat spacetime inward nonradial photon",
            Ray(origin, Vec3(-1, 1, 0)),
            0.0,
            Photon_Status::ESCAPED,
            Vec3(-1, 1, 0).normalize(),
            FLAT_SPACETIME_TOLERANCE
        },
        {
            "6.2 Flat spacetime outward nonradial photon",
            Ray(origin, Vec3(1, 1, 0)),
            0.0,
            Photon_Status::ESCAPED,
            Vec3(1, 1, 0).normalize(),
            FLAT_SPACETIME_TOLERANCE
        },
        {
            "6.3 Flat spacetime tangential photon",
            Ray(origin, Vec3(0, 1, 0)),
            0.0,
            Photon_Status::ESCAPED,
            Vec3(0, 1, 0),
            FLAT_SPACETIME_TOLERANCE
        },
        {
            "6.4 Flat spacetime arbitrary 3D photon",
            Ray(origin, Vec3(-1, 2, 3)),
            0.0,
            Photon_Status::ESCAPED,
            Vec3(-1, 2, 3).normalize(),
            FLAT_SPACETIME_TOLERANCE
        }
    };

    int passed_count = 0;

    // Run original regression tests (sections 1-4).
    for (std::size_t i = 0; i < 14; ++i) {
        if (run_test(tests[i])) {
            ++passed_count;
        }
    }

    // 5. Unresolved photon must not have an escape direction.

    const Photon_Data unresolved = trace_photon(
        Ray(origin, Vec3(-1, 1, 0)),
        1.0,
        0.01,
        100.0,
        10
    );

    const bool unresolved_passed =
        unresolved.status == Photon_Status::UNRESOLVED
        && !unresolved.escape_direction.has_value();

    std::cout << (unresolved_passed ? "[PASS] " : "[FAIL] ")
              << "5.1 Unresolved photon has no escape direction\n";

    if (unresolved_passed) {
        ++passed_count;
    }

    // Run analytical flat-spacetime tests (section 6).
    for (std::size_t i = 14; i < tests.size(); ++i) {
        if (run_test(tests[i])) {
            ++passed_count;
        }
    }

    const int total_tests =
        static_cast<int>(tests.size()) + 1;

    std::cout << "\nEscape direction tests: "
              << passed_count << "/" << total_tests
              << " passed.\n";

    return passed_count == total_tests ? TEST_PASS : TEST_FAIL;
}
