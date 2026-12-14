#ifndef BLACK_HOLE_RENDERER_INTEGRATOR_H
#define BLACK_HOLE_RENDERER_INTEGRATOR_H

#include "../Renderer_Classes/Vec3.h"
#include <cmath>

enum class Photon_Status {
    ACTIVE,
    CAPTURED,
    ESCAPED,
    UNRESOLVED,
    INVALID
};

struct State {
    double u;
    double v;

    State operator+(const State& other) const;
    State operator-(const State& other) const;
    State operator*(double scalar) const;
    State operator/(double scalar) const;
};

class Integrator {
private:
    Vec3 photon_position;
    State photon_trajectory;
    double black_hole_mass;
    double step_size;
    double angle;
    Vec3 basis_1;
    Vec3 basis_2;

public:
    Integrator(const Vec3& photon_position, State photon_trajectory, double black_hole_mass, double step_size, double angle, Vec3 basis_1, Vec3 basis_2);

    [[nodiscard]] const Vec3& get_photon_position() const;
    [[nodiscard]] State get_photon_trajectory() const;
    [[nodiscard]] double get_black_hole_mass() const;
    [[nodiscard]] double get_step_size() const;
    [[nodiscard]] double get_angle() const;
    [[nodiscard]] Vec3 get_basis_1() const;
    [[nodiscard]] Vec3 get_basis_2() const;

    [[nodiscard]] State derive_state(const State& state) const;
    [[nodiscard]] Vec3 derive_cartesian_position() const;
    void RK4();
    [[nodiscard]] Photon_Status check_status(double escape_radius) const;
    Photon_Status integrate(double escape_radius, int max_steps);
};

#endif //BLACK_HOLE_RENDERER_INTEGRATOR_H