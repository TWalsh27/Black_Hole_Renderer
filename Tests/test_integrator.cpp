#include "../Classes/Physics_Classes/Integrator.h"
#include "../Classes/Renderer_Classes/Vec3.h"
#include <iostream>
#include <iomanip>
#include <numbers>

#define TEST_FAIL 0
#define TEST_PASS 1

// A simple function that makes getting E(h) values less tedious
double euclidian_error_calc(double computed_u, double expected_u, double computed_v, double expected_v) {
    return std::sqrt(std::pow((computed_u - expected_u), 2) + std::pow((computed_v - expected_v), 2));
}

int main() {
    double M = 1;
    State initial_state(0.1, 0.1);
    double h = 0.01;
    double steps = 100;
    double expected_Q = 0.018;
    Vec3 position(10.0, 0.0, 0.0);

    Integrator integrator(position, initial_state, M, h);

    double max_error_Q = 0.00;

    for (int i = 0; i < steps; i++) {
        integrator.RK4();
        State intermediate = integrator.get_photon_trajectory();
        double current_Q = std::pow(intermediate.v, 2) + std::pow(intermediate.u, 2) - 2 * M * std::pow(intermediate.u, 3);
        max_error_Q = std::max(max_error_Q, std::abs(expected_Q - current_Q));
    }

    State result = integrator.get_photon_trajectory();

    double result_Q = std::pow(result.v, 2) + std::pow(result.u, 2) - 2 * M * std::pow(result.u, 3);

    double final_error_Q = std::abs(expected_Q - result_Q);

    std::cout << "Conservation (Q) Testing on " << initial_state.u << "," << initial_state.v << " with " << steps << " steps and " << h << " step size." << std::endl;
    std::cout << "Final Q: " << result_Q << std::endl;
    std::cout << "Maximum deviation: " << max_error_Q << std::endl;

    if (result_Q != expected_Q) return TEST_FAIL;

    return TEST_PASS;
}
