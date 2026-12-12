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

    Ray get_ray() const;
    double get_black_hole_mass() const;

    double find_radius() const;
    Vec3 find_orbital_normal() const;
    Vec3 find_basis_vector_1() const;
    Vec3 find_basis_vector_2() const;
    double find_direction_angle() const;
    double find_impact_param() const;
    double find_u() const;
    double find_v() const;
    State find_state() const;
};

#endif //BLACK_HOLE_RENDERER_RAY_TO_ORBITAL_H
