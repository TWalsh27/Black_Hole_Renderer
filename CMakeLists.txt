cmake_minimum_required(VERSION 4.1)
project(Black_Hole_Renderer)

set(CMAKE_CXX_STANDARD 20)

find_package(SDL3 CONFIG REQUIRED)

add_executable(Black_Hole_Renderer
        main.cpp
        Classes/Renderer_Classes/Window.cpp
        Classes/Renderer_Classes/Window.h
        Classes/Renderer_Classes/Vec3.cpp
        Classes/Renderer_Classes/Vec3.h
        Classes/Renderer_Classes/Ray.cpp
        Classes/Renderer_Classes/Ray.h
        Classes/Renderer_Classes/Camera.cpp
        Classes/Renderer_Classes/Camera.h
        Classes/Renderer_Classes/Sphere.cpp
        Classes/Renderer_Classes/Sphere.h
        Classes/Renderer_Classes/HitRecord.cpp
        Classes/Renderer_Classes/HitRecord.h
        Classes/Renderer_Classes/Material.cpp
        Classes/Renderer_Classes/Material.h
        Classes/Renderer_Classes/Scene.cpp
        Classes/Renderer_Classes/Scene.h
        Classes/Physics_Classes/Integrator.cpp
        Classes/Physics_Classes/Integrator.h
        Classes/Physics_Classes/Ray_To_Orbital.cpp
        Classes/Physics_Classes/Ray_To_Orbital.h
        Classes/Physics_Classes/Photon_Tracer.cpp
        Classes/Physics_Classes/Photon_Tracer.h
)

target_link_libraries(Black_Hole_Renderer PRIVATE SDL3::SDL3)

enable_testing()

# Integrator Test
add_executable(test_integrator
        Tests/Test_Scripts/test_integrator.cpp
        Classes/Physics_Classes/Integrator.cpp
        Classes/Physics_Classes/Ray_To_Orbital.cpp
        Classes/Renderer_Classes/Ray.cpp
        Classes/Renderer_Classes/Vec3.cpp
)

add_test(NAME IntegratorTest COMMAND test_integrator)

# Ray To Orbital Test
add_executable(test_ray_to_orbital
        Tests/Test_Scripts/test_ray_to_orbital.cpp
        Classes/Physics_Classes/Ray_To_Orbital.cpp
        Classes/Physics_Classes/Integrator.cpp
        Classes/Renderer_Classes/Ray.cpp
        Classes/Renderer_Classes/Vec3.cpp
)

add_test(NAME RayToOrbitalTest COMMAND test_ray_to_orbital)

# Trajectory Test
add_executable(test_trajectory
        Tests/Test_Scripts/test_trajectory.cpp
        Classes/Physics_Classes/Integrator.cpp
        Classes/Physics_Classes/Ray_To_Orbital.cpp
        Classes/Renderer_Classes/Ray.cpp
        Classes/Renderer_Classes/Vec3.cpp
)

add_test(NAME TrajectoryTest COMMAND test_trajectory)

# Camera Test
add_executable(test_camera
        Tests/Test_Scripts/test_camera.cpp
        Classes/Renderer_Classes/Camera.cpp
        Classes/Renderer_Classes/Ray.cpp
        Classes/Renderer_Classes/Vec3.cpp
)

add_test(NAME CameraTest COMMAND test_camera)

# Photon Tracer Test
add_executable(test_photon_tracer
        Tests/Test_Scripts/test_photon_tracer.cpp
        Classes/Physics_Classes/Photon_Tracer.cpp
        Classes/Renderer_Classes/Ray.cpp
        Classes/Renderer_Classes/Vec3.cpp
        Classes/Physics_Classes/Integrator.cpp
        Classes/Physics_Classes/Ray_To_Orbital.cpp)

add_test(NAME PhotonTracerTest COMMAND test_photon_tracer)

# Escape Direction Test
add_executable(test_escape_direction
        Tests/Test_Scripts/test_escape_direction.cpp
        Classes/Physics_Classes/Photon_Tracer.cpp
        Classes/Physics_Classes/Integrator.cpp
        Classes/Physics_Classes/Ray_To_Orbital.cpp
        Classes/Renderer_Classes/Ray.cpp
        Classes/Renderer_Classes/Vec3.cpp
)

add_test(NAME EscapeDirectionTest COMMAND test_escape_direction)

# Escape Convergence Test
add_executable(test_escape_convergence
        Tests/Test_Scripts/test_escape_convergence.cpp
        Classes/Physics_Classes/Photon_Tracer.cpp
        Classes/Physics_Classes/Integrator.cpp
        Classes/Physics_Classes/Ray_To_Orbital.cpp
        Classes/Renderer_Classes/Ray.cpp
        Classes/Renderer_Classes/Vec3.cpp
)

add_test(NAME EscapeConvergenceTest COMMAND test_escape_convergence)