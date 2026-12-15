#ifndef HITRECORD_H
#define HITRECORD_H

#include "Vec3.h"
#include "Sphere.h"

class HitRecord {
private:
    bool hit = false;
    double t{};
    Vec3 point{};
    Vec3 normal{};
    const Sphere * hit_object = nullptr;

public:
    HitRecord();
    HitRecord(bool hit, double t, Vec3 point, Vec3 normal, const Sphere * hit_object);

    [[nodiscard]] bool get_hit_status() const;
    [[nodiscard]] double get_t() const;
    [[nodiscard]] Vec3 get_hit_point() const;
    [[nodiscard]] Vec3 get_normal() const;
    [[nodiscard]] const Sphere * get_hit_object() const;
};

#endif //HITRECORD_H
