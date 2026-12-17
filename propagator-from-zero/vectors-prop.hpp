#pragma once

struct vector3D
{   
    double x{ 0.0 };
    double y{ 0.0 };
    double z{ 0.0 };


    vector3D() = default;
    vector3D(double x_val, double y_val, double z_val);

    double norm() const;
    double dot_prod(const vector3D&) const;

    vector3D cross_prod(const vector3D&) const;

    //double operator*(const vector3D&) const;
    vector3D operator+(const vector3D&) const;
    vector3D operator*(double scalar) const;

};

vector3D operator*(double scalar, const vector3D& vec);
