#include <cmath>
#include "propagator.hpp"


state::state(const vector3D& x1_init, const vector3D& x2_init)
	: x1{ x1_init }, x2{x2_init} {}

state state::operator+(const state& s) const {
	return state{ x1 + s.x1, x2 + s.x2 };
}

state state::operator*(double scalar) const {
	return state{ x1 * scalar , x2 * scalar};
}

state derivative(const state& s) {
	return state{ s.x2, total_acc(s.x1)};
}

state operator*(double scalar, const state& s) {
	return s * scalar;
}

vector3D two_body_acc(const vector3D& r) {
	return (-(Constants::MU / std::pow(r.norm(), 3))) * r;
}

vector3D j2_acc(const vector3D& r) {
	double const_a = (-3 / 2) * (Constants::J2) * (Constants::MU) * (Constants::RAD_EARTH * Constants::RAD_EARTH);
	double r5 = std::pow(r.norm(), 5);
	double z2_r2 = (r.z * r.z) / (r.norm() * r.norm());
	
	double x = (const_a / r5) * (1 - 5 * z2_r2);
	double y = (const_a / r5) * (1 - 5 * z2_r2);
	double z = (const_a / r5) * (3 - 5 * z2_r2);

	return vector3D{x,y,z};
}

vector3D total_acc(const vector3D& r) {
	return two_body_acc(r) + j2_acc(r);
}

state rk4_step(const state& s, double dt) {
	state k1 = derivative(s);
	state k2 = derivative(s + k1 * (0.5 * dt));
	state k3 = derivative(s + k2 * (0.5 * dt));
	state k4 = derivative(s + k3 * dt);
	return (s + (k1 + 2.0 * k2 + 2.0 * k3 + k4) * (dt / 6.0));
}

