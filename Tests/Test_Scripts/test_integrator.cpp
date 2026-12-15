#include "../../Classes/Physics_Classes/Integrator.h"
#include "../../Classes/Renderer_Classes/Vec3.h"
#include "../../Classes/Physics_Classes/Ray_To_Orbital.h"
#include <iostream>
#include <iomanip>
#include <numbers>
#include <cmath>
#include <string>
#include <vector>
#include <algorithm>

#define TEST_PASS 0
#define TEST_FAIL 1

double calculate_Q(const State& state, const double M) {
    return state.v * state.v + state.u * state.u - 2.0 * M * state.u * state.u * state.u;
}

double euclidean_error_calc(
    const double computed_u,
    const double expected_u,
    const double computed_v,
    const double expected_v
) {
    return std::sqrt(
        std::pow(computed_u - expected_u, 2) +
        std::pow(computed_v - expected_v, 2)
    );
}

bool doubles_are_equal(const double actual, const double expected, const double tolerance) {
    return std::abs(actual - expected) <= tolerance;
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

bool run_state_test(
    const std::string& test_name,
    const State& actual,
    const State& expected,
    const double tolerance
) {
    const double error = euclidean_error_calc(actual.u, expected.u, actual.v, expected.v);
    const bool passed = error <= tolerance;

    std::cout << "[" << (passed ? "PASS" : "FAIL") << "] "
              << test_name;

    if (!passed) {
        std::cout << " | expected: (" << expected.u << ", " << expected.v << ")"
                  << ", actual: (" << actual.u << ", " << actual.v << ")"
                  << ", error: " << error;
    }

    std::cout << std::endl;

    return passed;
}

State integrate_state(
    const State& initial_state,
    const double M,
    const double step_size,
    const int steps
) {
    const Vec3 position(10.0, 0.0, 0.0);
    const Vec3 direction(0.0, 10.0, 0.0);
    const Ray_To_Orbital RTO(Ray(position, direction), M);

    Integrator integrator(
        position,
        initial_state,
        M,
        step_size,
        0.0,
        RTO.find_basis_vector_1(),
        RTO.find_basis_vector_2()
    );

    for (int i = 0; i < steps; i++) {
        integrator.RK4();
    }

    return integrator.get_photon_trajectory();
}

bool run_conservation_test() {
    constexpr double M = 1.0;
    constexpr double step_size = 0.01;
    constexpr int steps = 100;
    constexpr double initial_angle = 0.0;
    constexpr double expected_Q = 0.018;
    constexpr double tolerance = 1e-9;

    const State initial_state(0.1, 0.1);
    const Vec3 position(10.0, 0.0, 0.0);
    const Vec3 direction(0.0, 10.0, 0.0);
    const Ray_To_Orbital RTO(Ray(position, direction), M);

    Integrator integrator(
        position,
        initial_state,
        M,
        step_size,
        initial_angle,
        RTO.find_basis_vector_1(),
        RTO.find_basis_vector_2()
    );

    double max_Q_error = 0.0;

    for (int i = 0; i < steps; i++) {
        integrator.RK4();

        const State intermediate = integrator.get_photon_trajectory();
        const double current_Q = calculate_Q(intermediate, M);
        max_Q_error = std::max(max_Q_error, std::abs(expected_Q - current_Q));
    }

    const State result = integrator.get_photon_trajectory();
    const double result_Q = calculate_Q(result, M);

    bool passed = true;

    passed = run_double_test(
        "1.1 Conservation final Q",
        result_Q,
        expected_Q,
        tolerance
    ) && passed;

    passed = run_double_test(
        "1.2 Conservation maximum Q deviation",
        max_Q_error,
        0.0,
        tolerance
    ) && passed;

    return passed;
}

struct PhotonSphereTestCase {
    std::string name;
    State initial_state;
    State expected_final_state;
    double tolerance;
};

bool run_photon_sphere_tests() {
    constexpr double M = 1.0;
    constexpr int steps = 1000;
    constexpr double step_size = 2.0 * std::numbers::pi / steps;
    constexpr double equilibrium = 1.0 / (3.0 * M);
    constexpr double perturbation = 1e-4;

    bool all_tests_passed = true;

    const std::vector<PhotonSphereTestCase> test_cases = {
        {
            "2.1 Perfectly circular photon orbit remains circular",
            State(equilibrium, 0.0),
            State(equilibrium, 0.0),
            1e-6
        },
        {
            "2.2 Slightly closer photon moves inward",
            State(equilibrium + perturbation, 0.0),
            State(0.360842, 0.0282555),
            1e-6
        },
        {
            "2.3 Slightly farther photon moves outward",
            State(equilibrium - perturbation, 0.0),
            State(0.307264, -0.0253805),
            1e-6
        }
    };

    for (const PhotonSphereTestCase& test_case : test_cases) {
        const State actual_final_state = integrate_state(
            test_case.initial_state,
            M,
            step_size,
            steps
        );

        all_tests_passed = run_state_test(
            test_case.name,
            actual_final_state,
            test_case.expected_final_state,
            test_case.tolerance
        ) && all_tests_passed;
    }

    return all_tests_passed;
}

bool run_angle_advancement_test() {
    constexpr double M = 1.0;
    constexpr double step_size = 0.01;
    constexpr int steps = 100;
    constexpr double initial_angle = 0.0;
    constexpr double expected_angle = 1.0;
    constexpr double tolerance = 1e-12;

    const State initial_state(0.1, 0.1);
    const Vec3 position(10.0, 0.0, 0.0);
    const Vec3 direction(0.0, 10.0, 0.0);
    const Ray_To_Orbital RTO(Ray(position, direction), M);

    Integrator integrator(
        position,
        initial_state,
        M,
        step_size,
        initial_angle,
        RTO.find_basis_vector_1(),
        RTO.find_basis_vector_2()
    );

    for (int i = 0; i < steps; i++) {
        integrator.RK4();
    }

    return run_double_test(
        "3.1 Angle advances by steps * step_size",
        integrator.get_angle(),
        expected_angle,
        tolerance
    );
}

double calculate_observed_order(
    const State& coarse_result,
    const State& medium_result,
    const State& fine_result
    ) {
    const double coarse_to_medium_error = euclidean_error_calc(
        coarse_result.u,
        medium_result.u,
        coarse_result.v,
        medium_result.v
    );

    const double medium_to_fine_error = euclidean_error_calc(
    medium_result.u,
    fine_result.u,
    medium_result.v,
    fine_result.v
);

return std::log2(coarse_to_medium_error / medium_to_fine_error);
}

struct RK4ConvergenceTestCase {
    std::string name;
    double coarse_step_size;
    int coarse_steps;
    double medium_step_size;
    int medium_steps;
    double fine_step_size;
    int fine_steps;
};

bool run_rk4_convergence_tests() {
    constexpr double M = 1.0;
    constexpr double minimum_expected_order = 3.90;
    constexpr double maximum_expected_order = 4.10;

    const State initial_state(0.1, 0.1);

    bool all_tests_passed = true;

    const std::vector<RK4ConvergenceTestCase> test_cases = {
        {
            "4.1 RK4 convergence order from h=0.2 to h=0.1",
            0.2,
            5,
            0.1,
            10,
            0.05,
            20
        },
        {
            "4.2 RK4 convergence order from h=0.1 to h=0.05",
            0.1,
            10,
            0.05,
            20,
            0.025,
            40
        },
        {
            "4.3 RK4 convergence order from h=0.05 to h=0.025",
            0.05,
            20,
            0.025,
            40,
            0.0125,
            80
        }
    };

    for (const RK4ConvergenceTestCase& test_case : test_cases) {
        const State coarse_result = integrate_state(
            initial_state,
            M,
            test_case.coarse_step_size,
            test_case.coarse_steps
        );

        const State medium_result = integrate_state(
            initial_state,
            M,
            test_case.medium_step_size,
            test_case.medium_steps
        );

        const State fine_result = integrate_state(
            initial_state,
            M,
            test_case.fine_step_size,
            test_case.fine_steps
        );

        const double observed_order = calculate_observed_order(
            coarse_result,
            medium_result,
            fine_result
        );

        const bool passed =
            std::isfinite(observed_order) &&
            observed_order >= minimum_expected_order &&
            observed_order <= maximum_expected_order;

        std::cout << "[" << (passed ? "PASS" : "FAIL") << "] "
                  << test_case.name
                  << " | observed order: " << observed_order
                  << std::endl;

        all_tests_passed = passed && all_tests_passed;
    }

    return all_tests_passed;
}

int main() {
    std::cout << std::setprecision(17);

    bool all_tests_passed = true;

    all_tests_passed = run_conservation_test() && all_tests_passed;
    all_tests_passed = run_photon_sphere_tests() && all_tests_passed;
    all_tests_passed = run_angle_advancement_test() && all_tests_passed;
    all_tests_passed = run_rk4_convergence_tests() && all_tests_passed;

    if (!all_tests_passed) {
        std::cout << "Integrator tests failed." << std::endl;
        return TEST_FAIL;
    }

    std::cout << "All integrator tests passed." << std::endl;
    return TEST_PASS;
}