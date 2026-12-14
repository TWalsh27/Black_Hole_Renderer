#ifndef UNTITLED1_VEC3_H
#define UNTITLED1_VEC3_H

class Vec3 {

private:

    double x{};
    double y{};
    double z{};

public:

    Vec3();
    Vec3(double x, double y, double z);

    [[nodiscard]] double get_x() const;
    [[nodiscard]] double get_y() const;
    [[nodiscard]] double get_z() const;

    [[nodiscard]] double get_length() const;
    [[nodiscard]] double get_length_squared() const;

    [[nodiscard]] Vec3 add_vectors (const Vec3& other) const;
    [[nodiscard]] Vec3 subtract_vectors (const Vec3& other) const;
    [[nodiscard]] Vec3 multiply_vector (double scalar) const;
    [[nodiscard]] Vec3 divide_vector (double scalar) const;
    [[nodiscard]] Vec3 normalize () const;
    [[nodiscard]] double dot(const Vec3& other) const;
    [[nodiscard]] Vec3 cross(const Vec3& other) const;
    [[nodiscard]] Vec3 reflect(const Vec3& surface) const;

    Vec3 operator+(const Vec3& other) const;
    Vec3 operator-(const Vec3& other) const;
    Vec3 operator*(double scalar) const;
    Vec3 operator/(double scalar) const;
};

#endif //UNTITLED1_VEC3_H