#include "../../Classes/Physics_Classes/Integrator.h"
#include "../../Classes/Physics_Classes/Ray_To_Orbital.h"
#include "../../Classes/Renderer_Classes/Ray.h"
#include <iostream>
#include <cmath>

#define TEST_PASS 0
#define TEST_FAIL 1

double calculate_Q(State state, double M) {
    double u = state.u;
    double v = state.v;

    return v * v + u * u - 2 * M * u * u * u;
}

int main() {

    // config
    Ray ray(Vec3(10,0,0), Vec3(-1,1,0).normalize());
    double M = 1.00;
    double step_size = 0.01;
    double escape_radius = 100;
    int max_steps = 305;
    double angle = 0.00;

    constexpr double tolerance = 1e-9;

    if (!std::isfinite(M) || M < 0.0) {
        std::cerr << "FAIL: Invalid black hole mass." << std::endl;
        return TEST_FAIL;
    }

    if (!std::isfinite(step_size) || step_size <= tolerance) {
        std::cerr << "FAIL: Invalid step size." << std::endl;
        return TEST_FAIL;
    }

    if (!std::isfinite(escape_radius) || escape_radius <= tolerance) {
        std::cerr << "FAIL: Invalid escape radius." << std::endl;
        return TEST_FAIL;
    }

    if (escape_radius <= 3.0 * M + tolerance) {
        std::cerr << "FAIL: Escape radius must be greater than photon sphere radius." << std::endl;
        return TEST_FAIL;
    }

    if (!std::isfinite(angle)) {
        std::cerr << "FAIL: Invalid initial angle." << std::endl;
        return TEST_FAIL;
    }

    Ray_To_Orbital RTO(ray, M);

    State initial_state = RTO.find_state();
    Vec3 basis_1 = RTO.find_basis_vector_1();
    Vec3 basis_2 = RTO.find_basis_vector_2();

    if (!std::isfinite(initial_state.u) || !std::isfinite(initial_state.v)) {
        std::cerr << "FAIL: Initial photon state contains non-finite values." << std::endl;
        return TEST_FAIL;
    }

    if (initial_state.u <= tolerance) {
        std::cerr << "FAIL: Initial photon state has invalid u." << std::endl;
        return TEST_FAIL;
    }

    if (!std::isfinite(basis_1.get_x()) ||
        !std::isfinite(basis_1.get_y()) ||
        !std::isfinite(basis_1.get_z())) {
        std::cerr << "FAIL: Basis vector 1 contains non-finite values." << std::endl;
        return TEST_FAIL;
    }

    if (!std::isfinite(basis_2.get_x()) ||
        !std::isfinite(basis_2.get_y()) ||
        !std::isfinite(basis_2.get_z())) {
        std::cerr << "FAIL: Basis vector 2 contains non-finite values." << std::endl;
        return TEST_FAIL;
    }

    Integrator integrator(ray.get_origin(), initial_state, M, step_size, angle, basis_1, basis_2);

    double expected_Q = std::pow(integrator.get_photon_trajectory().v, 2) + 0.008;

    Photon_Status status = integrator.integrate(escape_radius, max_steps);

    State final_state = integrator.get_photon_trajectory();
    double final_angle = integrator.get_angle();

    if (!std::isfinite(final_state.u) || !std::isfinite(final_state.v)) {
        std::cerr << "FAIL: Final photon state contains non-finite values." << std::endl;
        return TEST_FAIL;
    }

    if (!std::isfinite(final_angle)) {
        std::cerr << "FAIL: Final angle is non-finite." << std::endl;
        return TEST_FAIL;
    }

    std::cout << "Initial photon state:" << std::endl;
    std::cout << "  u: " << initial_state.u << std::endl;
    std::cout << "  v: " << initial_state.v << std::endl;
    std::cout << "  angle: " << angle << std::endl;

    std::cout << "Final photon state:" << std::endl;
    std::cout << "  u: " << final_state.u << std::endl;
    std::cout << "  v: " << final_state.v << std::endl;
    std::cout << "  angle: " << final_angle << std::endl;

    double final_Q = calculate_Q(integrator.get_photon_trajectory(), M);
    double Q_error = std::abs(final_Q - expected_Q);

    std::cout << "Final Q: " << final_Q << std::endl;

    if (!std::isfinite(Q_error) || Q_error > 1e-9) {
        std::cout << "Conservation test failed!" << std::endl;
        return TEST_FAIL;
    }

    std::cout << "Photon status: ";

    switch (status) {
        case Photon_Status::CAPTURED:
            std::cout << "CAPTURED" << std::endl;
            break;
        case Photon_Status::ESCAPED:
            std::cout << "ESCAPED" << std::endl;
            break;
        case Photon_Status::UNRESOLVED:
            std::cout << "UNRESOLVED" << std::endl;
            break;
        case Photon_Status::INVALID:
            std::cout << "INVALID" << std::endl;
            break;
        case Photon_Status::ACTIVE:
            std::cout << "ACTIVE" << std::endl;
            break;
    }

    return TEST_PASS;
}