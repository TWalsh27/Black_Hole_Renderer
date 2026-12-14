#ifndef SPHERE_H
#define SPHERE_H

#include "Vec3.h"
#include "Ray.h"
#include "Material.h"
#include <utility>
#include <cmath>
#include <optional>

class Sphere {
private:
    Vec3 center{};
    double radius{};
    const Material& material{};

public:
    Sphere(const Vec3& center, double radius, const Material& material);

    [[nodiscard]] Vec3 get_center() const;
    [[nodiscard]] double get_radius() const;
    [[nodiscard]] const Material& get_material() const;

    [[nodiscard]] std::optional<std::pair<double, double>> ray_sphere_intersection(const Ray& ray) const;
};

#endif //SPHERE_H