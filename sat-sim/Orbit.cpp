#include <iostream>
#include"Orbit.h"

using namespace std;


//Compute radius
double radius(double height)
{
    return height +  EARTH_RADIUS_METERS ;

}
//Compute angular velocity

double angularvelocity(Orbit orbit)
{
    double r = radius(orbit.altitude);
    double res = sqrt(orbit.mu / (r * r * r));
    return res;
}

//Compute position at time t

Vector3 position(Orbit orbit, double time)
{
    //x,y,z
    //theta = omega * t
    double r = radius(orbit.altitude);
    double omega = angularvelocity(orbit);
    double theta = omega * time;

    double x_orb = r * cos(theta);
    double y_orb = r * sin(theta);

    Vector3 pos;
    pos.x = x_orb;
    pos.y = y_orb * cos(orbit.inclination);
    pos.z = y_orb * sin(orbit.inclination);
    return pos;

}

Vector3 groundStationECEF(double lat, double lon)
{
    Vector3 res;
    res.x = EARTH_RADIUS_METERS* cos(lat) * cos(lon);
    res.y = EARTH_RADIUS_METERS * cos(lat) * sin(lon);
    res.z = EARTH_RADIUS_METERS * sin(lat) ;
    return res;
}


bool hasLineOfSight(const Vector3& sat, const Vector3& ground)
{
    // LOS vector from ground to satellite
    Vector3 los = {
        sat.x - ground.x,
        sat.y - ground.y,
        sat.z - ground.z
    };

    // Vector from ground to Earth center (origin)
    Vector3 g2c = {
        -ground.x,
        -ground.y,
        -ground.z
    };

    double los_mag2 = los.x * los.x + los.y * los.y + los.z * los.z;

    // Projection scalar
    double t = (g2c.x * los.x + g2c.y * los.y + g2c.z * los.z) / los_mag2;

    // Clamp t to the LOS segment
    if (t <= 0.0)
        return true;   // Closest point is ground station (on Earth surface)

    if (t >= 1.0)
        return true;   // Closest point is satellite (in space)

    // Closest point on LOS to Earth center
    Vector3 closest = {
        ground.x + t * los.x,
        ground.y + t * los.y,
        ground.z + t * los.z
    };

    // Distance from Earth center
    double d2 = closest.x * closest.x +
        closest.y * closest.y +
        closest.z * closest.z;

    return d2 > EARTH_RADIUS_METERS * EARTH_RADIUS_METERS;
}
double freeSpacePathLoss(double distance, double frequency)
{
    constexpr double c = 3e8;
    double lambda = c / frequency;
    return pow((4 * 3.14 * distance) / lambda, 2);
}
double computeCapacity(double distance)
{
    double fspl = freeSpacePathLoss(distance, FREQ);
    double receivedPower = TX_POWER_W / fspl;
    double snr = receivedPower / NOISE_W;
    return BANDWIDTH * log2(1 + snr);
}

