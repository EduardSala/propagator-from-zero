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

state derivative(const state& s, bool include_j2) {
	return state{ s.x2, two_body_acc(s.x1, include_j2)};
}

state operator*(double scalar, const state& s) {
	return s * scalar;
}

vector3D two_body_acc(const vector3D& r) {
	return (-(Constants::MU / std::pow(r.norm(), 3))) * r;
}

vector3D j2_acc(const vector3D& r) {
	
	double r_norm = r.norm();
	double r2 = r_norm * r_norm;
	double r5 = r2 * r2 * r_norm;
	double z2_r2 = (r.z * r.z) / r2;

	double const_a = -1.5 * (Constants::J2) * (Constants::MU) * (Constants::RAD_EARTH * Constants::RAD_EARTH);

	double x = const_a * r.x * (1.0 - 5.0 * z2_r2);
	double y = const_a * r.y * (1.0 - 5.0 * z2_r2);
	double z = const_a * r.z * (3.0 - 5.0 * z2_r2);

	return vector3D{x,y,z};
}

vector3D total_acc(const vector3D& r, bool include_j2) {
	vector3D a = two_body_acc(r);

	if (include_j2) {
		a = a + j2_acc(r);
	}

	return a;
}

state rk4_step(const state& s, double dt, bool include_j2) {
	state k1 = derivative(s, include_j2);
	state k2 = derivative(s + k1 * (0.5 * dt), include_j2);
	state k3 = derivative(s + k2 * (0.5 * dt), include_j2);
	state k4 = derivative(s + k3 * dt, include_j2);
	return (s + (k1 + 2.0 * k2 + 2.0 * k3 + k4) * (dt / 6.0));
}

vector3D ang_moment(const state& s) {
	return (s.x1.cross_prod(s.x2));
}

double tot_specific_energy(const state& s, bool include_j2) {

}

