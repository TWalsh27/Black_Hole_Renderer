#ifndef BLACK_HOLE_RENDERER_PHOTON_TRACER_H
#define BLACK_HOLE_RENDERER_PHOTON_TRACER_H

#include "Integrator.h"
#include "Ray_To_Orbital.h"
#include "../Renderer_Classes/Ray.h"
#include <optional>

struct Photon_Data {
    Photon_Status status = Photon_Status::INVALID;
    std::optional<Vec3> escape_direction;
};


[[nodiscard]] Photon_Data trace_photon(const Ray& ray, double black_hole_mass,
                                         double step_size, double escape_radius, int max_steps);

#endif //BLACK_HOLE_RENDERER_PHOTON_TRACER_H