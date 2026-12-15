#include "../../Classes/Physics_Classes/Ray_To_Orbital.h"
#include <iostream>
#include <iomanip>
#include <cmath>
#include <string>
#include <vector>

#define TEST_PASS 0
#define TEST_FAIL 1

double calculate_Q(const State& state, const double M) {
    const double u = state.u;
    const double v = state.v;

    return v * v + u * u - 2.0 * M * u * u * u;
}

double calculate_Q_from_impact_parameter(const double impact_parameter) {
    return 1.0 / (impact_parameter * impact_parameter);
}

bool doubles_are_equal(const double actual, const double expected, const double tolerance) {
    return std::abs(actual - expected) <= tolerance;
}

bool vectors_are_equal(const Vec3& actual, const Vec3& expected, const double tolerance) {
    return std::abs(actual.get_x() - expected.get_x()) <= tolerance &&
           std::abs(actual.get_y() - expected.get_y()) <= tolerance &&
           std::abs(actual.get_z() - expected.get_z()) <= tolerance;
}

void print_vector(const Vec3& vector) {
    std::cout << "<"
              << vector.get_x() << ", "
              << vector.get_y() << ", "
              << vector.get_z() << ">";
}

bool run_double_test(
    const std::string& test_name,
    const double actual,
    const double expected,
    const double tolerance
) {
    const bool passed = doubles_are_equal(actual, expected, tolerance);

    std::cout << "[" << (passed ? "PASS" : "FAIL") << "] "
              << test_name;

    if (!passed) {
        std::cout << " | expected: " << expected
                  << ", actual: " << actual
                  << ", error: " << std::abs(actual - expected);
    }

    std::cout << std::endl;

    return passed;
}

bool run_vector_test(
    const std::string& test_name,
    const Vec3& actual,
    const Vec3& expected,
    const double tolerance
) {
    const bool passed = vectors_are_equal(actual, expected, tolerance);

    std::cout << "[" << (passed ? "PASS" : "FAIL") << "] "
              << test_name;

    if (!passed) {
        std::cout << " | expected: ";
        print_vector(expected);
        std::cout << ", actual: ";
        print_vector(actual);
    }

    std::cout << std::endl;

    return passed;
}

bool run_state_test(
    const std::string& test_name,
    const State& actual,
    const State& expected,
    const double tolerance
) {
    const bool passed =
        doubles_are_equal(actual.u, expected.u, tolerance) &&
        doubles_are_equal(actual.v, expected.v, tolerance);

    std::cout << "[" << (passed ? "PASS" : "FAIL") << "] "
              << test_name;

    if (!passed) {
        std::cout << " | expected: (" << expected.u << ", " << expected.v << ")"
                  << ", actual: (" << actual.u << ", " << actual.v << ")";
    }

    std::cout << std::endl;

    return passed;
}

struct RayToOrbitalTestCase {
    std::string name;
    Vec3 origin;
    Vec3 direction;
    double mass;
    double expected_radius;
    Vec3 expected_orbital_normal;
    Vec3 expected_basis_vector_1;
    Vec3 expected_basis_vector_2;
    double expected_direction_angle;
    double expected_impact_parameter;
    State expected_state;
    double expected_Q;
};

bool run_ray_to_orbital_test_case(const RayToOrbitalTestCase& test_case) {
    constexpr double tolerance = 1e-5;

    const Ray ray(test_case.origin, test_case.direction.normalize());
    const Ray_To_Orbital RTO(ray, test_case.mass);

    bool passed = true;

    passed = run_double_test(
        test_case.name + " radius",
        RTO.find_radius(),
        test_case.expected_radius,
        tolerance
    ) && passed;

    passed = run_vector_test(
        test_case.name + " orbital normal",
        RTO.find_orbital_normal(),
        test_case.expected_orbital_normal,
        tolerance
    ) && passed;

    passed = run_vector_test(
        test_case.name + " basis vector 1",
        RTO.find_basis_vector_1(),
        test_case.expected_basis_vector_1,
        tolerance
    ) && passed;

    passed = run_vector_test(
        test_case.name + " basis vector 2",
        RTO.find_basis_vector_2(),
        test_case.expected_basis_vector_2,
        tolerance
    ) && passed;

    passed = run_double_test(
        test_case.name + " direction angle",
        RTO.find_direction_angle(),
        test_case.expected_direction_angle,
        tolerance
    ) && passed;

    passed = run_double_test(
        test_case.name + " impact parameter",
        RTO.find_impact_param(),
        test_case.expected_impact_parameter,
        tolerance
    ) && passed;

    const State actual_state = RTO.find_state();

    passed = run_state_test(
        test_case.name + " initial state",
        actual_state,
        test_case.expected_state,
        tolerance
    ) && passed;

    passed = run_double_test(
        test_case.name + " Q from state",
        calculate_Q(actual_state, test_case.mass),
        test_case.expected_Q,
        tolerance
    ) && passed;

    passed = run_double_test(
        test_case.name + " Q from impact parameter",
        calculate_Q_from_impact_parameter(RTO.find_impact_param()),
        test_case.expected_Q,
        tolerance
    ) && passed;

    return passed;
}

bool run_primary_ray_to_orbital_tests() {
    constexpr double M = 1.0;

    const std::vector<RayToOrbitalTestCase> test_cases = {
        {
            "1.1 Direction <-1, 1, 0>",
            Vec3(10, 0, 0),
            Vec3(-1, 1, 0),
            M,
            10.0,
            Vec3(0, 0, 1),
            Vec3(1, 0, 0),
            Vec3(0, 1, 0),
            2.35619,
            7.90569,
            State(0.1, 0.0894427),
            0.016
        },
        {
            "1.2 Direction <1, 1, 0>",
            Vec3(10, 0, 0),
            Vec3(1, 1, 0),
            M,
            10.0,
            Vec3(0, 0, 1),
            Vec3(1, 0, 0),
            Vec3(0, 1, 0),
            0.785398,
            7.90569,
            State(0.1, -0.0894427),
            0.016
        },
        {
            "1.3 Direction <0, 1, 0>",
            Vec3(10, 0, 0),
            Vec3(0, 1, 0),
            M,
            10.0,
            Vec3(0, 0, 1),
            Vec3(1, 0, 0),
            Vec3(0, 1, 0),
            1.5708,
            10.0 / std::sqrt(0.8),
            State(0.1, 0.0),
            0.008
        },
        {
            "1.4 Direction <-1, 0, 1>",
            Vec3(10, 0, 0),
            Vec3(-1, 0, 1),
            M,
            10.0,
            Vec3(0, -1, 0),
            Vec3(1, 0, 0),
            Vec3(0, 0, 1),
            2.35619,
            7.90569,
            State(0.1, 0.0894427),
            0.016
        },
{
    "1.5 Direction <1, -2, 3>",
    Vec3(3, 4, 12),
    Vec3(1, -2, 3),
    M,
    13.0,
    Vec3(0.960427, 0.0800356, -0.266785),
    Vec3(0.230769, 0.307692, 0.923077),
    Vec3(
        0.15596676987279934,
        -0.94811378527938539,
        0.27704623595826194
        ),
    std::acos(31.0 / (13.0 * std::sqrt(14.0))),
    10.89054158909905,
    State(0.07692307692307693, -0.05852007119771762),
    0.008431426225020532
        }
    };

    bool all_tests_passed = true;

    for (const RayToOrbitalTestCase& test_case : test_cases) {
        all_tests_passed = run_ray_to_orbital_test_case(test_case) && all_tests_passed;
    }

    return all_tests_passed;
}

bool run_orthogonality_tests() {
    constexpr double M = 1.0;
    constexpr double tolerance = 1e-10;

    const Ray ray(Vec3(3, 4, 12), Vec3(1, -2, 3).normalize());
    const Ray_To_Orbital RTO(ray, M);

    const Vec3 e1 = RTO.find_basis_vector_1();
    const Vec3 e2 = RTO.find_basis_vector_2();
    const Vec3 normal = RTO.find_orbital_normal();

    bool passed = true;

    passed = run_double_test(
        "2.1 Basis vector 1 magnitude",
        e1.get_length(),
        1.0,
        tolerance
    ) && passed;

    passed = run_double_test(
        "2.2 Basis vector 2 magnitude",
        e2.get_length(),
        1.0,
        tolerance
    ) && passed;

    passed = run_double_test(
        "2.3 Orbital normal magnitude",
        normal.get_length(),
        1.0,
        tolerance
    ) && passed;

    passed = run_double_test(
        "2.4 Basis vector 1 dot basis vector 2",
        e1.dot(e2),
        0.0,
        tolerance
    ) && passed;

    passed = run_double_test(
        "2.5 Basis vector 1 dot orbital normal",
        e1.dot(normal),
        0.0,
        tolerance
    ) && passed;

    passed = run_double_test(
        "2.6 Basis vector 2 dot orbital normal",
        e2.dot(normal),
        0.0,
        tolerance
    ) && passed;

    passed = run_vector_test(
        "2.7 Basis vector 1 cross basis vector 2",
        e1.cross(e2),
        Vec3(0.960427, 0.0800356, -0.266785),
        1e-5
    ) && passed;

    return passed;
}

int main() {
    std::cout << std::setprecision(17);

    bool all_tests_passed = true;

    all_tests_passed = run_primary_ray_to_orbital_tests() && all_tests_passed;
    all_tests_passed = run_orthogonality_tests() && all_tests_passed;

    if (!all_tests_passed) {
        std::cout << "Ray_To_Orbital tests failed." << std::endl;
        return TEST_FAIL;
    }

    std::cout << "All Ray_To_Orbital tests passed." << std::endl;
    return TEST_PASS;
}