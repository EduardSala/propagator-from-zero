#include <cmath>
#include "vectors-prop.hpp"
#include "propagator.hpp"

vector3D::vector3D(double x_val, double y_val, double z_val)
	: x{ x_val }, y{ y_val }, z{z_val} {}

double vector3D::norm() const {
	return (std::sqrt(x * x + y * y + z * z));
}

double vector3D::dot_prod(const vector3D& vec2) const {
	return (x * vec2.x + y * vec2.y + z * vec2.z);
}

/*
double vector3D::operator*(const vector3D& vec2) const {
	return dot_prod(vec2);
}
*/

vector3D vector3D::operator+(const vector3D& vec2) const {
	return vector3D{x+vec2.x, y + vec2.y, z + vec2.z};
}


vector3D vector3D::operator*(double scalar) const {
	return vector3D{ x*scalar, y*scalar, z*scalar };
}

vector3D vector3D::cross_prod(const vector3D& vec2) const {
	double rx = y * vec2.z - z * vec2.y;
	double ry = z * vec2.x - x * vec2.z;
	double rz = x * vec2.y - y * vec2.x;

	return vector3D{ rx, ry, rz };
}

vector3D operator*(double scalar, const vector3D& vec) {
	return vec*scalar;
}


