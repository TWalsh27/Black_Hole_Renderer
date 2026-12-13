#include "../../Classes/Physics_Classes/Ray_To_Orbital.h"
#include <iostream>
#include <iomanip>
#include <numbers>
#include <cmath>
#include <algorithm>

#define TEST_PASS 0
#define TEST_FAIL 1

double calculate_Q(State state, double M) {
    double u = state.u;
    double v = state.v;

    return v * v + u * u - 2 * M * u * u * u;
}

int main() {

    // Config
    Ray ray(Vec3(10,0,0), Vec3(-1,1,0).normalize());
    double angle = 0;
    double M = 1;
    Ray_To_Orbital RTO(ray, M);
    double step_size = 0.005;
    Vec3 e1 = RTO.find_basis_vector_1();
    Vec3 e2 = RTO.find_basis_vector_2();
    Vec3 photon_position = (ray.get_origin());
    int steps = 200;
    double initial_Q = 0.016;
    Vec3 normal = RTO.find_orbital_normal();

    State initial_state = RTO.find_state();

    Integrator integrator(photon_position, initial_state, M, step_size, angle, e1, e2);

    double tolerance = 1e-10;

    double max_Q_error = 0.0;

    std::cout << std::setprecision(17);

    std::cout << "Step\tAngle\tX\tY\tZ" << std::endl;

    for (auto i = 0; i <= steps; i++) {
        State state = integrator.get_photon_trajectory();

        // numerical validity test
        if (!std::isfinite(state.u) ||
        !std::isfinite(state.v) ||
        !std::isfinite(integrator.get_angle()) ||
        state.u <= 0) {
            std::cout << "Invalid orbital state!" << std::endl;
            return TEST_FAIL;
        }

        Vec3 position = integrator.derive_cartesian_position();

        // Invalid Cartesian coordinate test
        if (!std::isfinite(position.get_x()) ||
            !std::isfinite(position.get_y()) ||
            !std::isfinite(position.get_z())) {
            std::cout << "Invalid Cartesian position!" << std::endl;
            return TEST_FAIL;
            }

        if (i % 10 == 0) {
            std::cout << i << "\t"
                      << integrator.get_angle() << "\t"
                      << position.get_x() << "\t"
                      << position.get_y() << "\t"
                      << position.get_z() << std::endl;
        }

        double Q = calculate_Q(integrator.get_photon_trajectory(), M);
        double Q_error = std::abs(Q - initial_Q);

        // conservation test
        if (!std::isfinite(Q) || Q_error > tolerance) {
            std::cout << "Conservation test failed!" << std::endl;
            return TEST_FAIL;
        }

        max_Q_error = std::max(max_Q_error, Q_error);

        double plane_error = std::abs(position.dot(normal));

        // plane test
        if (plane_error > tolerance) {
            std::cout << "Plane conservation test failed!" << std::endl;
            return TEST_FAIL;
        }

        double radius_error = std::abs(position.get_length() - 1.0 / integrator.get_photon_trajectory().u);

        // radius test
        if (radius_error > tolerance) {
            std::cout << "Radius consistency test failed!" << std::endl;
            return TEST_FAIL;
        }

        // unexpected capture test
        if (state.u >= 1.0 / (2.0 * M)) {
            std::cout << "Unexpected photon capture!" << std::endl;
            return TEST_FAIL;
        }

        if (i < steps) {
            integrator.RK4();
        }
    }

    double final_angle = integrator.get_angle();
    double expected_angle = angle + steps * step_size;

    // final angle test
    if (!std::isfinite(final_angle) ||
        std::abs(final_angle - expected_angle) > tolerance) {
        std::cout << "Final angle test failed!" << std::endl;
        return TEST_FAIL;
        }

    std::cout << "Maximum conservation error: " << max_Q_error << std::endl;

    return TEST_PASS;
}