#include "Integrator.h"

// Constructors -------------------

Integrator::Integrator(const Vec3& photon_position, State photon_trajectory, double black_hole_mass, double step_size, double angle, Vec3 basis_1, Vec3 basis_2) :
    photon_position(photon_position), photon_trajectory(photon_trajectory), black_hole_mass(black_hole_mass), step_size(step_size), angle(angle),  basis_1(basis_1), basis_2(basis_2) {}

// Getters ------------------------

const Vec3& Integrator::get_photon_position() const {
    return photon_position;
}

State Integrator::get_photon_trajectory() const {
    return photon_trajectory;
}

double Integrator::get_black_hole_mass() const {
    return black_hole_mass;
}

double Integrator::get_step_size() const {
    return step_size;
}

double Integrator::get_angle() const {
    return angle;
}

Vec3 Integrator::get_basis_1() const {
    return basis_1;
}

Vec3 Integrator::get_basis_2() const {
    return basis_2;
}

// Methods -------------------------

State Integrator::derive_state(const State& state) const {
    double M = black_hole_mass;
    double u = state.u;
    double v = state.v;

    // The following is derived from the formula f(u,v) = {v, 3Mu^2 - u}

    State derived_state{};

    derived_state.u = v;
    derived_state.v = 3 * M * u * u - u;

    return derived_state;
}

Vec3 Integrator::derive_cartesian_position() const {
    return (get_basis_1() * std::cos(get_angle()) + get_basis_2() * std::sin(get_angle())) / get_photon_trajectory().u;
}

// The function below returns the next RK4 step using the formulas described in the notes that I will one day attach to this repo
void Integrator::RK4() {
    State k1 = derive_state(photon_trajectory);
    State k2 = derive_state(photon_trajectory + k1 * (step_size / 2));
    State k3 = derive_state(photon_trajectory + k2 * (step_size / 2));
    State k4 = derive_state(photon_trajectory + k3 * step_size);

    // Advance state
    photon_trajectory = (photon_trajectory + (k1 + k2 * 2 + k3 * 2 + k4) * step_size/6);

    // Advance angle
    angle += step_size;
}

// This function checks the status of a particle and determines its fate along its course with an enum defined in the header
Photon_Status Integrator::check_status(double escape_radius) const {

    // Check invalid conditions
    if (!std::isfinite(escape_radius)
        || escape_radius <= 0
        || escape_radius <= 3 * get_black_hole_mass()
        || !isfinite(get_photon_trajectory().u)
        || !isfinite(get_photon_trajectory().v)
        || !std::isfinite(get_black_hole_mass())
        || get_black_hole_mass() < 0
        || !std::isfinite(get_angle())
        || (get_photon_trajectory().u <= 0 && get_photon_trajectory().v >= 0))
        return Photon_Status::INVALID;

    // Photon has reached or crossed the event horizon
    if (get_black_hole_mass() > 0 && get_photon_trajectory().u >= 1.0/(2 * get_black_hole_mass()))
        return Photon_Status::CAPTURED;

    // If the photon is traveling with a .u less than 1/R(escape), and the particle has a negative .v, then it escapes
    if (get_photon_trajectory().u <= 1.0 / escape_radius &&
        get_photon_trajectory().v < 0)
        return Photon_Status::ESCAPED;

    // Particle fate has not been derived yet. Keep iterating
    return Photon_Status::ACTIVE;
}

// This function tracks the status of a particle across its path until it stops being active or reaches the maximum step count
Photon_Status Integrator::integrate(double escape_radius, int max_steps) {

    // Check for validity
    if (!std::isfinite(step_size) || step_size <= 0 || max_steps <= 0)
        return Photon_Status::INVALID;

    int iteration_counter = 0;

    // Run RK4() until status changes
    while (true) {
        Photon_Status status = check_status(escape_radius);

        if (status != Photon_Status::ACTIVE)
            return status;

        // Maximum steps reached, return unresolved
        if (iteration_counter == max_steps)
            return Photon_Status::UNRESOLVED;

        RK4();
        iteration_counter++;
    }
}

State State::operator+(const State& other) const {
    return {u + other.u, v + other.v};
}

State State::operator-(const State& other) const {
    return {u - other.u, v - other.v};
}

State State::operator*(double scalar) const {
    return {u * scalar, v * scalar};
}

State State::operator/(double scalar) const {
    return {u / scalar, v / scalar};
}