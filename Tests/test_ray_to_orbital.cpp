#include "../Classes/Physics_Classes/Ray_To_Orbital.h"
#include <iostream>
#include <iomanip>

#define TEST_PASS 0
#define TEST_FAIL 1

int main() {

    // Config
    double M = 1;
    Ray ray1(Vec3(10,0,0), Vec3(-1,1,0).normalize());
    Ray ray2(Vec3(10,0,0), Vec3(1,1,0).normalize());
    Ray ray3(Vec3(10,0,0), Vec3(0,1,0).normalize());
    Ray ray4(Vec3(10,0,0), Vec3(-1,0,-1).normalize());
    Ray ray5(Vec3(3,4,12), Vec3(1,-2,3).normalize());

    Ray_To_Orbital test_RTO1(ray1, 1);
    Ray_To_Orbital test_RTO2(ray2, 1);
    Ray_To_Orbital test_RTO3(ray3, 1);
    Ray_To_Orbital test_RTO4(ray4, 1);
    Ray_To_Orbital test_RTO5(ray5, 1);

    State state = test_RTO5.find_state();
    double impact_param = test_RTO5.find_impact_param();
    double Q1 = std::pow(state.v,2) + std::pow(state.u, 2) - 2 * M * std::pow(state.u,3);
    double Q2 = 1 / std::pow(impact_param,2);

    double tolerance = std::pow(10,-10);
    
    std::cout << std::setprecision(16);
    std::cout << "Initial state: (" << state.u << "," << state.v << ")" << std::endl;
    std::cout << "Impact parameter: " << impact_param << std::endl;
    std::cout << "Q1: " << Q1 << '\n';
    std::cout << "Q2: " << Q2 << '\n';

    // Tests
    if (!(std::abs(Q1 - Q2) <= tolerance)) return TEST_FAIL;

    // WE ARE COOKING
    return TEST_PASS;
}