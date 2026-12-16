#include "Photon_Tracer.h"

Photon_Status trace_photon(const Ray& ray, double black_hole_mass, double step_size, double escape_radius, int max_steps) {
    // Validate ray
    if (ray.get_direction().get_length() == 0) return Photon_Status::INVALID;

    if (!std::isfinite(ray.get_direction().get_x())
        || !std::isfinite(ray.get_direction().get_y())
        || !std::isfinite(ray.get_direction().get_z())) return Photon_Status::INVALID;

    if (!std::isfinite(ray.get_origin().get_x())
        || !std::isfinite(ray.get_origin().get_y())
        || !std::isfinite(ray.get_origin().get_z())) return Photon_Status::INVALID;

    if (!std::isfinite(black_hole_mass) || black_hole_mass < 0) return Photon_Status::INVALID;

    if (ray.get_origin().get_length() <= 2 * black_hole_mass) return Photon_Status::INVALID;

    // Validate remaining parameters
    if (!std::isfinite(step_size) || step_size <= 0) return Photon_Status::INVALID;

    if (!std::isfinite(escape_radius)
        || escape_radius <= 3 * black_hole_mass ||
        escape_radius <= ray.get_origin().get_length()) return Photon_Status::INVALID;

    if (max_steps <= 0) return Photon_Status::INVALID;

    // Now that we know that the params are valid, we start by ensuring we have a normalized tangential and radial direction.
    const Vec3 direction = ray.get_direction().normalize();
    const Vec3 radial_direction = ray.get_origin().normalize();

    // We then construct a new ray.
    Ray new_ray(ray.get_origin(), direction);

    // Set a tolerance for the radial calculation
    constexpr double radial_tolerance = 1e-10;

    // Classify radial rays using the dot product of the vectors. Negative = inward (CAPTURED), Positive = outward (ESCAPED)
    if (radial_direction.cross(direction).get_length() <= radial_tolerance) {

        // Special case of M = 0
        if (black_hole_mass == 0) return Photon_Status::ESCAPED;

        const double dot_prod = radial_direction.dot(direction);
        if (dot_prod < 0) return Photon_Status::CAPTURED;
        return Photon_Status::ESCAPED;
    }

    // Now we can finally construct our RTO
    Ray_To_Orbital RTO(new_ray, black_hole_mass);

    // Find necessary components of RTO
    const Vec3 initial_position = new_ray.get_origin();
    const State initial_state = RTO.find_state();
    const double initial_angle = 0.00;
    const Vec3 e1 = RTO.find_basis_vector_1();
    const Vec3 e2 = RTO.find_basis_vector_2();

    Integrator integrator(initial_position, initial_state, black_hole_mass, step_size, initial_angle, e1, e2);

    return integrator.integrate(escape_radius, max_steps);
}