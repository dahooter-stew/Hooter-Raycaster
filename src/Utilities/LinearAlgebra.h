#pragma once
#include <cmath>

/*====================================================================================================================================*/
// - 2D Vectors -
/*====================================================================================================================================*/
class vect2f
{
public:
	vect2f() :x(0.0f), y(0.0f) {}
	vect2f(float x, float y) : x(x), y(y) {}
	float Magnitude() const;
	void Normalize();
	void RotatePerp();

public:
	//Vector Operation Operator Overloads
	friend vect2f operator +(const vect2f& lhs, const vect2f& rhs);
	friend vect2f operator +(const vect2f& lhs, float rhs);
	friend vect2f operator -(const vect2f& lhs, const vect2f& rhs);
	friend vect2f operator -(const vect2f& lhs, float rhs);
	friend vect2f operator *(const vect2f& lhs, float rhs);

public:
	float x;
	float y;
};

//Vector Operation Functions
float DotProduct(vect2f v1, vect2f v2);
float DotProduct(float ax, float ay, float bx, float by);
float CrossProduct(vect2f v1, vect2f v2);
float CrossProduct(float ax, float ay, float bx, float by);
vect2f VectSubtract(vect2f a, vect2f b);
vect2f VectSubtract(vect2f v, float s);
vect2f VectAdd(vect2f a, vect2f b);
vect2f VectAdd(vect2f v, float s);
vect2f VectMultiply(vect2f a, vect2f b);
vect2f VectMultiply(vect2f v, float s);

/*====================================================================================================================================*/
// - 3D Vectors -
/*====================================================================================================================================*/
class vect3f
{
public:
	vect3f() : x(0), y(0), z(0) {}
	vect3f(float X, float Y, float Z) : x(X), y(Y), z(Z) {}
	float Magnitude() const;
	void Normalize();

public:
	//Vector Operation Operator Overloads
	friend vect3f operator +(const vect3f& lhs, const vect3f& rhs);
	friend vect3f operator +(const vect3f& lhs, float rhs);
	friend vect3f operator -(const vect3f& lhs, const vect3f& rhs);
	friend vect3f operator -(const vect3f& lhs, float rhs);
	friend vect3f operator *(const vect3f& lhs, float rhs);

public:
	float x;
	float y;
	float z;
};

//Vector Operations
float DotProduct(vect3f v1, vect3f v2);
float DotProduct(float ax, float ay, float az, float bx, float by, float bz);
vect3f CrossProduct(vect3f v1, vect3f v2);
vect3f CrossProduct(float ax, float ay, float az, float bx, float by, float bz);
vect3f VectSubtract(vect3f a, vect3f b);
vect3f VectSubtract(vect3f v, float s);
vect3f VectAdd(vect3f a, vect3f b);
vect3f VectAdd(vect3f v, float s);
vect3f VectMultiply(vect3f a, vect3f b);
vect3f VectMultiply(vect3f v, float s);