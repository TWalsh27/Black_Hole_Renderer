#include "../../Classes/Physics_Classes/Integrator.h"
#include "../../Classes/Physics_Classes/Ray_To_Orbital.h"
#include "../../Classes/Renderer_Classes/Ray.h"
#include <iostream>
#include <cmath>
#include <iomanip>
#include <iterator>

namespace {
using Status = Photon_Status;
constexpr double M = 1.0;
constexpr double step_size = 0.01;
constexpr double escape_radius = 100.0;
constexpr double initial_angle = 0.0;
constexpr double conservation_tolerance = 1e-9;

struct TestCase {
    double dx, dy;  // All rays start at (10, 0, 0) with dz = 0.
    int max_steps;
    Status status;
    double initial_v, final_u, final_v, angle, final_Q;
};

// Rows follow the original test numbers. Initial v for 1-3 follows from
// v = -sqrt(1 - 2M/r) * dx / (r * dy) for these rays with dy > 0.
constexpr TestCase cases[] = {
    // dx   dy   steps   expected status     initial v    final u     final v    angle   Q
    {-1,   0.2,  10000,  Status::CAPTURED,    0.447214,   0.501406,    0.456845,  0.94,  0.208},
    {-1,   1.0,  10000,  Status::ESCAPED,     0.0894427,  0.00953347, -0.126138,  3.06,  0.016},
    { 1,   0.2,  10000,  Status::ESCAPED,    -0.447214,   0.00947872, -0.455974,  0.20,  0.208},
    {-1,   0.5,  10000,  Status::CAPTURED,    0.178885,   0.500495,    0.200619,  4.11,  0.040},
    {-1,   0.6,  10000,  Status::ESCAPED,     0.149071,   0.00839904, -0.173646,  4.51,  0.0302222},
    {-1,   1.0,     10,  Status::UNRESOLVED,  0.0894427,  0.108589,    0.0822761, 0.10,  0.016},
    {-1,   1.0,     -1,  Status::INVALID,     0.0894427,  0.1,         0.0894427, 0.00,  0.016},
    {-1,   1.0,    306,  Status::ESCAPED,     0.0894427,  0.00953347, -0.126138,  3.06,  0.016},
    {-1,   1.0,    305,  Status::UNRESOLVED,  0.0894427,  0.0107944,  -0.126040,  3.05,  0.016}
};

const char* status_name(Status status) {
    switch (status) {
        case Status::CAPTURED:   return "CAPTURED";
        case Status::ESCAPED:    return "ESCAPED";
        case Status::UNRESOLVED: return "UNRESOLVED";
        case Status::INVALID:    return "INVALID";
        case Status::ACTIVE:     return "ACTIVE";
    }
    return "UNKNOWN";
}

double calculate_Q(State s) {
    return s.v * s.v + s.u * s.u - 2 * M * s.u * s.u * s.u;
}

bool finite_vector(const Vec3& v) {
    return std::isfinite(v.get_x()) && std::isfinite(v.get_y()) && std::isfinite(v.get_z());
}

// The reference output was printed with six significant digits.
double rounding_tolerance(double expected) {
    return 0.5 * std::pow(10.0, std::floor(std::log10(std::abs(expected))) - 5) + 1e-14;
}

bool run_case(const TestCase& t, std::size_t number) {
    bool passed = true;
    auto check = [&](const char* field, double actual, double expected, double tolerance) {
        if (!std::isfinite(actual) || !std::isfinite(expected) ||
            std::abs(actual - expected) > tolerance) {
            std::cerr << "Test " << number << " " << field << ": expected " << expected
                      << " +/- " << tolerance << ", got " << actual << '\n';
            passed = false;
        }
    };

    Ray ray(Vec3(10, 0, 0), Vec3(t.dx, t.dy, 0).normalize());
    Ray_To_Orbital orbital(ray, M);
    State initial = orbital.find_state();
    Vec3 basis_1 = orbital.find_basis_vector_1();
    Vec3 basis_2 = orbital.find_basis_vector_2();
    check("initial u", initial.u, 0.1, 1e-12);
    check("initial v", initial.v, t.initial_v, rounding_tolerance(t.initial_v));
    if (!finite_vector(basis_1) || !finite_vector(basis_2)) {
        std::cerr << "Test " << number << " has a non-finite basis vector\n";
        return false;
    }
    if (!passed) return false;

    Integrator integrator(ray.get_origin(), initial, M, step_size, initial_angle, basis_1, basis_2);
    check("initial angle", integrator.get_angle(), initial_angle, 1e-12);
    const Status actual = integrator.integrate(escape_radius, t.max_steps);
    if (actual != t.status) {
        std::cerr << "Test " << number << " status: expected " << status_name(t.status)
                  << ", got " << status_name(actual) << '\n';
        passed = false;
    }

    const State result = integrator.get_photon_trajectory();
    check("final u", result.u, t.final_u, rounding_tolerance(t.final_u));
    check("final v", result.v, t.final_v, rounding_tolerance(t.final_v));
    check("final angle", integrator.get_angle(), t.angle, 1e-10);
    check("final Q", calculate_Q(result), t.final_Q, rounding_tolerance(t.final_Q));
    check("Q conservation", calculate_Q(result), calculate_Q(initial), conservation_tolerance);
    if (t.status == Status::INVALID) {
        check("unchanged u", result.u, initial.u, 0.0);
        check("unchanged v", result.v, initial.v, 0.0);
    }
    return passed;
}
} // namespace

int main() {
    std::cerr << std::setprecision(16);
    std::size_t passed = 0;
    for (std::size_t i = 0; i < std::size(cases); ++i) {
        const bool ok = run_case(cases[i], i + 1);
        if (ok) ++passed;
        std::cout << (ok ? "PASS" : "FAIL") << " Test " << i + 1
                  << " (max_steps = " << cases[i].max_steps << ")\n";
    }
    std::cout << passed << '/' << std::size(cases) << " trajectory tests passed.\n";
    return passed == std::size(cases) ? 0 : 1;
}
