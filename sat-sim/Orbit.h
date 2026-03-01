#pragma once
using namespace std;
#include <iostream>
#include "Vector3.h"


struct Orbit
{
    double altitude;
    double inclination;
    double mu;
};
    // Use constexpr for constants known at compile time (recommended for most cases)
   constexpr double MASS_OF_EARTH_KG = 5.9722e24;

    // Example usage with universal gravitational constant (G)
   constexpr  double UNIVERSAL_GRAVITATIONAL_CONSTANT_G = 6.674e-11;
   constexpr double EARTH_RADIUS_METERS = 6371000.0;
   constexpr double MU_EARTH = 3.986004418e14;

   constexpr double TX_POWER_W = 10.0;      // 10 W
   constexpr double BANDWIDTH = 20e6;       // 20 MHz
   constexpr double NOISE_W = 1e-13;       // thermal noise
   constexpr double FREQ = 2e9; // 2 GHz


   double radius(double height);
   Vector3 position(Orbit orbit, double time);
   double angularvelocity(Orbit orbit);
   Vector3 groundStationECEF(double lat, double lon);
   bool hasLineOfSight(const Vector3& sat, const Vector3& ground);

   double freeSpacePathLoss(double distance, double frequency);
   double computeCapacity(double distance);

