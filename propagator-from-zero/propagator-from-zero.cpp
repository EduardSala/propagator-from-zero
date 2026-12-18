// propagator-from-zero.cpp: definisce il punto di ingresso dell'applicazione.
//

#include "propagator-from-zero.h"
#include "vectors-prop.hpp"
#include "propagator.hpp"
#include <iomanip>

using namespace std;

int main()
{	
	vector3D r{ 7000,0,0 };
	vector3D v{ 0,7.546,0 };

	cout << std::setprecision(12);
	
	double v2 = v.dot_prod(v);
	double eps = 0.5 * v2 - (Constants::MU) / r.norm();

	vector3D h = r.cross_prod(v);

	cout << "Specific mechanical energy = " << eps << endl;
	cout << "Angular momentum = " << h.norm() << endl;

	double deltaT = 10.0;
	double time_counter = 0.0;

	state s_loop{ r,v };

	while (time_counter < 6000) {
		s_loop = rk4_step(s_loop, deltaT);
		time_counter += deltaT;
	}
	cout << "-----" << endl;

	double v_fin = s_loop.x2.dot_prod(s_loop.x2);
	double r_fin = s_loop.x1.norm();
	double eps_fin = 0.5 * (v_fin) - (Constants::MU) / r_fin;
	vector3D h_fin = s_loop.x1.cross_prod(s_loop.x2);

	cout << "Specific mechanical energy = " << eps_fin << endl;
	cout << "Angular momentum = " << h_fin.norm() << endl;

	return 0;
}
