#include"Vector3.h"
#include <iostream>
#include <cmath>
using namespace std;

Vector3 add(Vector3 v1, Vector3 v2)
{
    Vector3 res;
    res.x = v1.x + v2.x;
    res.y = v1.y + v2.y;
    res.z = v1.z + v2.z;

    return res;


}

Vector3 multiply(Vector3 v1, double scalar)
{
    Vector3 res;
    res.x = v1.x * scalar;
    res.y = v1.y * scalar;
    res.z = v1.z * scalar;

    return res;
}

double magnitude(Vector3 vec)
{
    return  std::sqrt(vec.x * vec.x + vec.y * vec.y + vec.z * vec.z);
}