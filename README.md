Will formalize later.

This project is still in development, and as such I've only attached a few instructions if you want to download and run it early.

Dependencies as of December 14th:
  SDL3:x64-windows 
    (version 3.4.14)
  vcpkg-cmake-config:x64-w
    (version 2026-7-21)
  vcpkg-cmake:x64-windows
    (Version 2025-08-07)

The main.cpp file currently houses the renderer and a few helper functions. It's a bit messy but it works. Please note that it currently doesn't possess any of the numerical integrations
that have been developed in the numerical-integration branch.

All classes can be found in /Classes, while individual classes are separated into /Renderer_Classes and /Physics_Classes.

All tests can be found in /Tests, including test results and drivers. Please note that if you're viewing the project through the main branch, the Tests directory only contains a driver for the integrator.
