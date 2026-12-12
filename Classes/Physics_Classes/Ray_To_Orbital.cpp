// TODO: only works for nonradial rays right now. Dividing by zero is a BIG nono.

#include "Ray_To_Orbital.h"

// Constructors ----------------------------------------

Ray_To_Orbital::Ray_To_Orbital(Ray ray, double black_hole_mass) : ray(ray), black_hole_mass(black_hole_mass) {}

// Getters ---------------------------------------------

Ray Ray_To_Orbital::get_ray() const {
    return ray;
}

double Ray_To_Orbital::get_black_hole_mass() const {
    return black_hole_mass;
}

// Methods ---------------------------------------------

double Ray_To_Orbital::find_radius() const {
    return ray.get_origin().get_length();
}

Vec3 Ray_To_Orbital::find_orbital_normal() const {
    Vec3 temp_vector = ray.get_origin().cross(ray.get_direction());
    return temp_vector.normalize();
}

Vec3 Ray_To_Orbital::find_basis_vector_1() const {
    return ray.get_origin().normalize();
}

Vec3 Ray_To_Orbital::find_basis_vector_2() const {
    Vec3 normal = find_orbital_normal();
    return normal.cross(find_basis_vector_1());
}

double Ray_To_Orbital::find_direction_angle() const {
    double dot_prod = find_basis_vector_1().dot(ray.get_direction());
    double clamped_dot_product = std::clamp(dot_prod, -1.00, 1.00);
    return std::acos(clamped_dot_product);
}

double Ray_To_Orbital::find_impact_param() const {
    Vec3 temp_vector = ray.get_origin().cross(ray.get_direction());
    double magnitude = temp_vector.get_length();
    return magnitude / std::sqrt(1 - 2 * get_black_hole_mass() / find_radius());
}

double Ray_To_Orbital::find_u() const {
    return 1 / find_radius();
}

double Ray_To_Orbital::find_v() const {
    double numerator_term_1 = -std::sqrt(1 - 2 * get_black_hole_mass() / find_radius());
    double denominator_term_1 = find_radius();
    double numerator_term_2 = find_basis_vector_1().dot(ray.get_direction());
    double denominator_term_2 = find_basis_vector_1().cross(ray.get_direction()).get_length();

    return (numerator_term_1 / denominator_term_1) * (numerator_term_2 / denominator_term_2);
}

State Ray_To_Orbital::find_state() const {
    return State(find_u(), find_v());
}

