#ifndef UNTITLED1_RAY_H
#define UNTITLED1_RAY_H

#include "Vec3.h"

class Ray {

private:

    Vec3 origin{};
    Vec3 direction{};

public:

    Ray();
    Ray(const Vec3& origin, const Vec3& direction);

    [[nodiscard]] Vec3 get_origin() const;
    [[nodiscard]] Vec3 get_direction() const;

    [[nodiscard]] Vec3 at(double t) const;
};


#endif //UNTITLED1_RAY_H