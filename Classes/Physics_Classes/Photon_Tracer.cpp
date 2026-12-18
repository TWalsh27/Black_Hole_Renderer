#include "Photon_Tracer.h"

Photon_Data trace_photon(const Ray& ray, double black_hole_mass, double step_size, double escape_radius, int max_steps) {

    Photon_Data data;

    // Validate ray
    if (ray.get_direction().get_length() == 0) return data;

    if (!std::isfinite(ray.get_direction().get_x())
        || !std::isfinite(ray.get_direction().get_y())
        || !std::isfinite(ray.get_direction().get_z())) return data;

    if (!std::isfinite(ray.get_origin().get_x())
        || !std::isfinite(ray.get_origin().get_y())
        || !std::isfinite(ray.get_origin().get_z())) return data;

    if (!std::isfinite(black_hole_mass) || black_hole_mass < 0) return data;

    if (ray.get_origin().get_length() <= 2 * black_hole_mass) return data;

    // Validate remaining parameters
    if (!std::isfinite(step_size) || step_size <= 0) return data;

    if (!std::isfinite(escape_radius)
        || escape_radius <= 3 * black_hole_mass ||
        escape_radius <= ray.get_origin().get_length()) return data;

    if (max_steps <= 0) return data;

    // Now that we know that the params are valid, we start by ensuring we have a normalized photon direction.
    // We also create a normalized radial direction for the radial ray edge case.
    const Vec3 direction = ray.get_direction().normalize();
    const Vec3 radial_direction = ray.get_origin().normalize();

    // We then construct a new ray.
    const Ray new_ray(ray.get_origin(), direction);

    // Set a tolerance for the radial calculation
    constexpr double radial_tolerance = 1e-10;

    // Classify radial rays using the dot product of the vectors. Negative = inward (CAPTURED), Positive = outward (ESCAPED)
    if (radial_direction.cross(direction).get_length() <= radial_tolerance) {

        // Special case of M = 0
        if (black_hole_mass == 0) {
            data.status = Photon_Status::ESCAPED;
            data.escape_direction = direction;
            return data;
        }

        const double dot_prod = radial_direction.dot(direction);
        if (dot_prod < 0) {
            data.status = Photon_Status::CAPTURED;
            return data;
        }

        data.status = Photon_Status::ESCAPED;
        data.escape_direction = radial_direction;
        return data;
    }

    // Now we can finally construct our RTO
    const Ray_To_Orbital RTO(new_ray, black_hole_mass);

    // Find necessary components of RTO
    const Vec3 initial_position = new_ray.get_origin();
    const State initial_state = RTO.find_state();
    constexpr double initial_angle = 0.00;
    const Vec3 e1 = RTO.find_basis_vector_1();
    const Vec3 e2 = RTO.find_basis_vector_2();

    Integrator integrator(initial_position, initial_state, black_hole_mass, step_size, initial_angle, e1, e2);

    // Integrate the photon to find it's final status.
    data.status = integrator.integrate(escape_radius, max_steps);

    // If the photon has escaped, we find its components here.
    if (data.status == Photon_Status::ESCAPED) {
        const State final_state = integrator.get_photon_trajectory();

        constexpr double derivative_tolerance = 1e-12;

        // Validate the state
        if (!std::isfinite(final_state.u)
        || !std::isfinite(final_state.v)
        || final_state.v >= -derivative_tolerance) {
            data.status = Photon_Status::INVALID;
            return data;
        }

        const double final_angle = integrator.get_angle() - final_state.u / final_state.v;

        // Validate the angle
        if (!std::isfinite(final_angle)) {
            data.status = Photon_Status::INVALID;
            return data;
        }

        const double final_cos = std::cos(final_angle);
        const double final_sin = std::sin(final_angle);
        const Vec3 escape_direction = e1 * final_cos + e2 * final_sin;
        data.escape_direction = escape_direction;
    }

    return data;
}