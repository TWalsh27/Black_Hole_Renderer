#include "../../Classes/Physics_Classes/Photon_Tracer.h"
#include <iostream>

#define TEST_PASS 0
#define TEST_FAIL 1

void print_photon_status(const Photon_Status status) {
    switch (status) {
        case Photon_Status::CAPTURED:
            std::cout << "Photon captured!" << std::endl;
            break;
        case Photon_Status::ESCAPED:
            std::cout << "Photon escaped!" << std::endl;
            break;
        case Photon_Status::UNRESOLVED:
            std::cout << "Photon unresolved!" << std::endl;
            break;
        case Photon_Status::INVALID:
            std::cout << "Photon invalid!" << std::endl;
            break;
        case Photon_Status::ACTIVE:
            std::cout << "Photon still active!" << std::endl;
            break;
    }
}

void test_ray(const Ray& ray, double M, double step_size, double escape_radius, int max_steps) {
    Photon_Status status = trace_photon(ray, M, step_size, escape_radius, max_steps);
    print_photon_status(status);
}

int main() {
    //config
    double M = 1.00;
    double step_size = 0.01;
    double escape_radius = 100.00;
    int max_steps = 10;
    Vec3 origin(10,0,0);
    Vec3 direction(-1,1,0);

    Ray ray(origin, direction);

    test_ray(ray, M, step_size, escape_radius, max_steps);

    return TEST_PASS;
}