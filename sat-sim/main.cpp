#include <iostream>
#include <fstream>
#include <cmath>
#include "Orbit.h"
#include "Vector3.h"


int main()
{
	Orbit orbit;
	orbit.altitude = 50000;
	orbit.inclination = 45 * 3.14 / 180;
	orbit.mu = MU_EARTH;
	double dt = 10;
	double t = 5400;
	// --- Ground station ---
	double lat = 0.0 * 3.14 / 180.0;   // equator
	double lon = 0.0 * 3.14 / 180.0;
	Vector3 ground = groundStationECEF(lat, lon);

	//std::ofstream file("orbit.csv");
	//file << "time, x, y, z\n";

	//for (double i = 0; i < t; i += dt)
	//{
	//	Vector3 pos = position(orbit,i);
	//	bool visible = hasLineOfSight(pos, ground);

	//	file << i << "," << pos.x << "," << pos.y << "," << pos.z << "\n";
	//}
	//file.close();
	//std::cout << "Orbit propagation complete.\n";


	//std::ofstream file("visibility.csv");
	//file << "time,visible\n";

	//// --- Time loop ---
	//for (double i = 0; i < t; i += dt)
	//{
	//	Vector3 satPos = position(orbit, i);
	//	bool visible = hasLineOfSight(satPos, ground);
	//	double distance = magnitude(add(satPos, multiply(ground, -1)));

	//	double capacity = 0.0;
	//	if (hasLineOfSight(satPos, ground))
	//		capacity = computeCapacity(distance);

	//	file << t << "," << capacity << "\n";


	//	file << i << "," << (visible ? 1 : 0) << "\n";
	//}

	//file.close();
	//std::cout << "Simulation complete.\n";



	std::ofstream file("capacity.csv");
	file << "time,visible,capacity\n";

	// ---- Time loop ----
	for (double i = 0.0; i <= t; i += dt)
	{
		Vector3 satPos = position(orbit, i);

		// Distance between satellite and ground
		Vector3 diff = add(satPos, multiply(ground, -1));
		Vector3 los = add(satPos, multiply(ground, -1));
		double distance = magnitude(los);

		bool visible = hasLineOfSight(satPos, ground);

		double capacity = 0.0;
		if (visible)
			capacity = computeCapacity(distance);

		std::cout << i << " " << distance << " " << visible << " " << capacity << std::endl;


		file << i << "," << (visible ? 1 : 0) << "," << capacity << "\n";
	}
	file.close();
	std::cout << "Capacity simulation complete.\n";


	return 0;
}


