#ifndef BLACK_HOLE_RENDERER_RAY_TO_ORBITAL_H
#define BLACK_HOLE_RENDERER_RAY_TO_ORBITAL_H

#include "../Renderer_Classes/Ray.h"
#include "Integrator.h"
#include "../Renderer_Classes/Vec3.h"
#include <algorithm>

class Ray_To_Orbital {
private:
    Ray ray;
    double black_hole_mass;

public:
    Ray_To_Orbital(Ray ray, double black_hole_mass);

    [[nodiscard]] Ray get_ray() const;

    [[nodiscard]] double get_black_hole_mass() const;

    [[nodiscard]] double find_radius() const;

    [[nodiscard]] Vec3 find_orbital_normal() const;

    [[nodiscard]] Vec3 find_basis_vector_1() const;

    [[nodiscard]] Vec3 find_basis_vector_2() const;

    [[nodiscard]] double find_direction_angle() const;

    [[nodiscard]] double find_impact_param() const;

    [[nodiscard]] double find_u() const;

    [[nodiscard]] double find_v() const;

    [[nodiscard]] State find_state() const;
};

#endif //BLACK_HOLE_RENDERER_RAY_TO_ORBITAL_H
