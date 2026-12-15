#include "Camera.h"
#include <cmath>
#include <numbers>

// Constructors ---------------------

Camera::Camera(const Vec3& position, const double image_width, const double image_height, const double focal_length, const double fov, const Vec3& world_up, const Vec3& target) :
    position(position), image_width(image_width), image_height(image_height), focal_length(focal_length), fov(fov), world_up(world_up), target(target),
forward((target - position).normalize()), right(forward.cross(world_up).normalize()), true_up(right.cross(forward)) {
    constexpr double tolerance = 1e-10;

    if (forward.get_length() < tolerance)
        throw std::invalid_argument("Camera position and target coincide.");

    if (right.get_length() < tolerance)
        throw std::invalid_argument("Invalid camera reference up vector.");
}

// Methods ---------------------------

Vec3 Camera::get_position() const {
    return position;
}

double Camera::get_width() const {
    return image_width;
}

double Camera::get_height() const {
    return image_height;
}

double Camera::get_ratio() const {
    return aspect_ratio;
}

double Camera::get_vp_height() const {
    return viewport_height;
}

double Camera::get_vp_width() const {
    return viewport_width;
}

double Camera::get_focal_length() const {
    return focal_length;
}

double Camera::get_fov() const {
    return fov;
}

Vec3 Camera::get_world_up() const {
    return world_up;
}

Vec3 Camera::get_target() const {
    return target;
}

Vec3 Camera::get_forward() const {
    return forward;
}

Vec3 Camera::get_right() const {
    return right;
}

Vec3 Camera::get_true_up() const {
    return true_up;
}

// Methods -------------------------------

Ray Camera::get_ray_for_pixel(const double x, const double y) const {

    const double width = get_width();
    const double height = get_height();
    const double fov = get_fov();

    // get pixels to Normalized Device Coordinates using NDC formulas
    const double ndc_x = (2 * x) / width - 1;
    const double ndc_y = 1 - (2 * y) / height;

    // get viewport x and y values from NDC values
    const double vp_x = ndc_x * tan((fov * std::numbers::pi/180)/2) * get_ratio();
    const double vp_y = ndc_y * tan((fov * std::numbers::pi/180)/2);

    const Vec3 direction = (get_forward() + get_right() * vp_x + get_true_up() * vp_y).normalize();

    Ray result_ray(get_position(), direction);

    return result_ray;
}