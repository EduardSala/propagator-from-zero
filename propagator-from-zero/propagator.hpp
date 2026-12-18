#pragma once
#include "vectors-prop.hpp"

namespace Constants {
	inline constexpr double MU{ 398600.4418 };
	inline constexpr double J2{ 1.08262668e-3 };
	inline constexpr double RAD_EARTH{ 6378.137 };
}

struct state {
	vector3D x1{};
	vector3D x2{};

	state() = default;
	state(const vector3D& x1_init, const vector3D& x2_init);

	state operator+(const state& s) const;
	state operator*(double scalar) const;
};


state operator*(double scalar, const state& s);
state derivative(const state& s, bool include_j2 = true);
vector3D two_body_acc(const vector3D& r);
vector3D j2_acc(const vector3D& r);
vector3D total_acc(const vector3D& r,bool include_j2 = true);
state rk4_step(const state& s, double dt, bool include_j2 = true);
vector3D ang_moment(const state& s);