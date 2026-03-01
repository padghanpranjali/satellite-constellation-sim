#pragma once
#include<iostream>
#include <math.h>
struct Vector3 {
    double x, y, z;
};

Vector3 add(Vector3 v1, Vector3 v2);
Vector3 multiply(Vector3 v1, double scalar);
double magnitude(Vector3 vec);

