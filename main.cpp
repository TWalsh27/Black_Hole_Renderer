#include "Classes/Renderer_Classes/Vec3.h"
#include "Classes/Renderer_Classes/Ray.h"
#include "Classes/Renderer_Classes/Camera.h"
#include "Classes/Renderer_Classes/Sphere.h"
#include "Classes/Renderer_Classes/Window.h"
#include "Classes/Renderer_Classes/HitRecord.h"
#include "Classes/Renderer_Classes/Material.h"
#include "Classes/Renderer_Classes/Scene.h"
#include "Classes/Physics_Classes/Photon_Tracer.h"
#include <iostream>
#include <chrono>
#include <vector>
#include <cfloat>
#include <SDL3/SDL.h>
#include <algorithm>

// Main helper functions:

// Takes in an RGB value and returns a uint32_t
uint32_t get_pixel(const double r, const double g, const double b)
{
    // clamp RGB values for edge cases
    const double clamped_r = std::clamp(r, 0.00, 1.00);
    const double clamped_g = std::clamp(g, 0.00, 1.00);
    const double clamped_b = std::clamp(b, 0.00, 1.00);

    // cast them to uint8_t
    uint8_t a = 255;
    auto casted_r = static_cast<uint8_t> (clamped_r * 255);
    auto casted_g = static_cast<uint8_t> (clamped_g * 255);
    auto casted_b = static_cast<uint8_t> (clamped_b * 255);

    // bit shift them into uint32 value
    uint32_t pixel = (a << 24) | (casted_r << 16) | (casted_g << 8) | casted_b;

    return pixel;
}

// Takes in a pair of intersections and determines the closest valid t value
double get_closest_positive_t(const std::pair<double, double>& intersects)
{
    double chosen_intersect = -1;

    if (intersects.first > 0)
        chosen_intersect = intersects.first;

    if (intersects.second > 0 &&
        (chosen_intersect < 0 || intersects.second < chosen_intersect))
    {
        chosen_intersect = intersects.second;
    }

    return chosen_intersect;
}

// Takes in a ray and a container of all spheres in the scene. Returns the closest hit of said ray on the spheres
HitRecord find_closest_hit(const Ray& test_ray, const std::vector<Sphere>& sphere_container)
{
    HitRecord empty_hit_record;

    const Sphere * closest_sphere = nullptr;

    double closest_t = DBL_MAX;

    // loop over objects in scene to get closest sphere
    for (const Sphere& curr : sphere_container)
    {
        auto intersects = curr.ray_sphere_intersection(test_ray);

        if (intersects) {
            double chosen_intersect = get_closest_positive_t(intersects.value());

            if (chosen_intersect < closest_t && chosen_intersect > 0)
            {
                closest_t = chosen_intersect;
                closest_sphere = &curr;
            }
        }
    }

    if (closest_sphere == nullptr)
        return empty_hit_record; // exit early, miss

    // get remaining hit record data
    Vec3 hit_point = test_ray.at(closest_t);
    Vec3 normal = (hit_point - closest_sphere->get_center()).normalize();

    HitRecord full_hit_record(true, closest_t, hit_point, normal, closest_sphere);

    // return after init of full hit record
    return full_hit_record;
}

Vec3 get_normalized_color(const uint32_t color) {
    auto r = (color >> 16 & 0xFF) / 255.0;
    auto g = (color >> 8 & 0xFF) / 255.0;
    auto b = (color & 0xFF) / 255.0;

    Vec3 color_vector(r,g,b);

    return color_vector;
}

Vec3 get_background_color(const Vec3& direction) {
    auto r = (direction.get_x() + 1) / 2;
    auto g = (direction.get_y() + 1) / 2;
    auto b = (direction.get_z() + 1) / 2;

    Vec3 color_vector(r,g,b);

    return color_vector;
}

Vec3 trace_ray(const Ray& ray, const Scene& scene, int depth)
{
    Vec3 current_direction = ray.get_direction();

    const std::vector<Sphere>& sphere_container = scene.get_sphere_container();
    const Vec3& light_position = scene.get_light_position();

    HitRecord hit_record = find_closest_hit(ray, sphere_container);

    if (hit_record.get_hit_status())
    {
        // hit

        // init shadow ray
        Vec3 shadow_origin = hit_record.get_hit_point() + hit_record.get_normal() * 0.001;
        Vec3 light_direction = (light_position - hit_record.get_hit_point()).normalize();
        Ray shadow_ray(shadow_origin, light_direction);

        HitRecord shadow_hit_record = find_closest_hit(shadow_ray, sphere_container);

        double light_distance = (light_position - hit_record.get_hit_point()).get_length();

        bool in_shadow = shadow_hit_record.get_hit_status() && shadow_hit_record.get_t() < light_distance;

        // init brightness to .15 (in shadow)
        double brightness = .15;

        // correct brightness if not in shadow
        if (!in_shadow)
            brightness = brightness + .85 * std::max(0.0, hit_record.get_normal().dot(light_direction));

        Material sphere_material = hit_record.get_hit_object()->get_material();

        Vec3 local_rgb = sphere_material.get_base_color() * brightness;

        if (depth <= 0 || sphere_material.get_reflectivity() == 0)
            return local_rgb;

        // get reflection ray component
        Vec3 incoming_direction = current_direction;
        Vec3 reflection_direction = incoming_direction.reflect(hit_record.get_normal());
        Vec3 reflection_origin = hit_record.get_hit_point() + hit_record.get_normal() * 0.001;

        // init reflection ray
        Ray reflection_ray(reflection_origin, reflection_direction);

        Vec3 reflection_color_vector = trace_ray(reflection_ray, scene, depth - 1);

        Vec3 final_rgb = local_rgb * (1 - sphere_material.get_reflectivity()) + (reflection_color_vector * sphere_material.get_reflectivity());

        return final_rgb;
    }

    // miss

    Vec3 final_rgb = get_background_color(current_direction);

    return final_rgb;
}

int main(int argc, char* argv[]) {

    constexpr double WIDTH = 200;
    constexpr double HEIGHT = 150;

    Vec3 camera_pos(10,0,0);
    Vec3 camera_target(0,0,0);
    Vec3 world_up(0,0,1);
    double focal_length = 90.00;
    double FOV = 90.00;
    double mass = 1.00;
    double step_size = 0.00125;
    double escape_radius = 100.00;
    int max_steps = 10000;
    int samples_per_pixel = 1;

    Camera camera(camera_pos, WIDTH, HEIGHT, focal_length, FOV, world_up, camera_target);

    // Allocate memory for pixel buffer
    std::vector<uint32_t> buffer_mem(WIDTH * HEIGHT);

    // Colors
    constexpr uint32_t CAPTURED_COLOR   = 0xFF000000;
    constexpr uint32_t ESCAPED_COLOR    = 0xFFB4D9F5;
    constexpr uint32_t UNRESOLVED_COLOR = 0xFFFF00FF;
    constexpr uint32_t INVALID_COLOR    = 0xFFFF0000;
    constexpr uint32_t ACTIVE_COLOR     = 0xFFFFFF00;

    // For testing purposes.
    int num_captured = 0;
    int num_escaped = 0;
    int num_unresolved = 0;
    int num_invalid = 0;
    int num_active = 0;

    const auto render_start_time = std::chrono::high_resolution_clock::now();

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int index = y * WIDTH + x;

            Ray ray = camera.get_ray_for_pixel(x + 0.5, y + 0.5);

            uint32_t pixel;

            Photon_Status status = trace_photon(ray, mass, step_size, escape_radius, max_steps);
            
            switch (status) {
                case Photon_Status::CAPTURED: // Black
                    pixel = CAPTURED_COLOR;
                    num_captured++;
                    break;
                case Photon_Status::ESCAPED: // Light blue
                    pixel = ESCAPED_COLOR;
                    num_escaped++;
                    break;
                case Photon_Status::UNRESOLVED: // Magenta
                    pixel = UNRESOLVED_COLOR;
                    num_unresolved++;
                    break;
                case Photon_Status::INVALID: // Red
                    pixel = INVALID_COLOR;
                    num_invalid++;
                    break;
                case Photon_Status::ACTIVE: // Yellow
                    pixel = ACTIVE_COLOR;
                    num_active++;
                    break;
            }

            buffer_mem[index] = pixel;
        }
    }

    const auto render_end_time = std::chrono::high_resolution_clock::now();
    const std::chrono::duration<double> render_duration = render_end_time - render_start_time;

    const int total_photons = num_captured + num_escaped + num_unresolved + num_invalid + num_active;

    std::cout << "Black hole render completed in " << render_duration.count() << " seconds." << std::endl;
    std::cout << "Photon counters:" << std::endl;
    std::cout << "  Captured:   " << num_captured << std::endl;
    std::cout << "  Escaped:    " << num_escaped << std::endl;
    std::cout << "  Unresolved: " << num_unresolved << std::endl;
    std::cout << "  Invalid:    " << num_invalid << std::endl;
    std::cout << "  Active:     " << num_active << std::endl;
    std::cout << "  Total:      " << total_photons << std::endl;

    // The code below is used for the window, and it thus not related to the logic above

    Window Test_Window("Test Window", WIDTH, HEIGHT);

    if (!Test_Window.initialize())
        return 1;

    SDL_Texture * texture = SDL_CreateTexture(Test_Window.getRenderer(),
                                    SDL_PIXELFORMAT_ARGB8888,
                                    SDL_TEXTUREACCESS_STREAMING,
                                    WIDTH, HEIGHT);

    if (!texture) {
        std::cerr << SDL_GetError() << '\n';
        return 1;
    }

    SDL_UpdateTexture(texture, nullptr, buffer_mem.data(), WIDTH * sizeof(uint32_t));

    bool running = true;

    SDL_Event event;

    while (running)
    {
        Test_Window.clear();
        SDL_RenderTexture(Test_Window.getRenderer(), texture, nullptr, nullptr);
        Test_Window.present();

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT)
                running = false;
        }
    }

    SDL_DestroyTexture(texture);

    return 0;
}