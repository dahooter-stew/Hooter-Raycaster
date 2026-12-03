#include "LinearAlgebra.h"

/*====================================================================================================================================*/
// - 2D Vectors -
/*====================================================================================================================================*/

//Float Vectors
float vect2f::Magnitude() const
{
	return sqrtf((x * x) + (y * y));
}
void vect2f::Normalize()
{
	float magnitude = Magnitude();
  if (magnitude < 0.001f)
    return;
	x /= magnitude;
	y /= magnitude;
}
void vect2f::RotatePerp()
{
	float buff = x;
	x = y;
	y = -buff;
}

//Vector Operations Operator Overloads
vect2f operator+(const vect2f& lhs, const vect2f& rhs)
{
	return vect2f(lhs.x + rhs.x, lhs.y + rhs.y);
}

vect2f operator+(const vect2f& lhs, float rhs)
{
	return vect2f(lhs.x + rhs, lhs.y + rhs);
}

vect2f operator-(const vect2f& lhs, const vect2f& rhs)
{
	return vect2f(lhs.x - rhs.x, lhs.y - rhs.y);
}

vect2f operator-(const vect2f& lhs, float rhs)
{
	return vect2f(lhs.x - rhs, lhs.y - rhs);
}

vect2f operator*(const vect2f& lhs, float rhs)
{
	return vect2f(lhs.x * rhs, lhs.y * rhs);
}

//Vector Operation Fuctions
float DotProduct(vect2f v1, vect2f v2)
{
	return (v1.x * v2.x) + (v1.y * v2.y);
}
float DotProduct(float ax, float ay, float bx, float by)
{
	// return (ax * bx) + (ay * by);
  return (ax * by) - (ay * bx);
}
float CrossProduct(vect2f v1, vect2f v2)
{
	return (v1.x * v2.y) - (v1.y * v2.x);
}
float CrossProduct(float ax, float ay, float bx, float by)
{
	return (ax * bx) - (ay * by);
}

vect2f VectSubtract(vect2f a, vect2f b)
{
	return vect2f(a.x - b.x, a.y - b.y);
}

vect2f VectSubtract(vect2f v, float s)
{
	return vect2f(v.x - s, v.y - s);
}

vect2f VectAdd(vect2f a, vect2f b)
{
	return vect2f(a.x + b.x, a.y + b.y);
}

vect2f VectAdd(vect2f v, float s)
{
	return vect2f(v.x + s, v.y + s);
}

vect2f VectMultiply(vect2f a, vect2f b)
{
	return vect2f(a.x * b.x, a.y * b.y);
}

vect2f VectMultiply(vect2f v, float s)
{
	return vect2f(v.x * s, v.y * s);
}

/*====================================================================================================================================*/
// - 3D Vectors -
/*====================================================================================================================================*/

//Float Vectors
float vect3f::Magnitude() const
{
	return sqrtf((x * x) + (y * y) + (z * z));
}
void vect3f::Normalize()
{
	float magnitude = Magnitude();
  if (magnitude < 0.001f)
    return;
	x /= magnitude;
	y /= magnitude;
	z /= magnitude;
}

//Vector Operations Operator Overloads
vect3f operator+(const vect3f& lhs, const vect3f& rhs)
{
	return vect3f(lhs.x + rhs.x, lhs.y + rhs.y, lhs.z + rhs.z);
}

vect3f operator+(const vect3f& lhs, float rhs)
{
	return vect3f(lhs.x + rhs, lhs.y + rhs, lhs.z + rhs);
}

vect3f operator-(const vect3f& lhs, const vect3f& rhs)
{
	return vect3f(lhs.x - rhs.x, lhs.y - rhs.y, lhs.z - rhs.z);
}

vect3f operator-(const vect3f& lhs, float rhs)
{
	return vect3f(lhs.x - rhs, lhs.y - rhs, lhs.z - rhs);
}

vect3f operator*(const vect3f& lhs, float rhs)
{
	return vect3f(lhs.x * rhs, lhs.y * rhs, lhs.z * rhs);
}

//Vector Operation Functions
float DotProduct(vect3f v1, vect3f v2)
{
	return (v1.x * v2.x) + (v1.y * v2.y) + (v1.z * v2.z);
}
float DotProduct(float ax, float ay, float az, float bx, float by, float bz)
{
	return (ax * bx) + (ay * by) + (az * bz);
}
vect3f CrossProduct(vect3f v1, vect3f v2)
{
	vect3f out;

	out.x = v1.y * v2.z - v1.z * v2.y;
	out.y = v1.z * v2.x - v1.x * v2.z;
	out.z = v1.x * v2.y - v1.y * v2.x;

	return out;
}
vect3f CrossProduct(float ax, float ay, float az, float bx, float by, float bz)
{
	vect3f out;

	out.x = ay * bz - az * by;
	out.y = az * bx - ax * bz;
	out.z = ax * by - ay * bx;

	return out;
}

vect3f VectSubtract(vect3f a, vect3f b)
{
	return vect3f(a.x - b.x, a.y - b.y, a.z - b.z);
}

vect3f VectSubtract(vect3f v, float s)
{
	return vect3f(v.x - s, v.y - s, v.z - s);
}

vect3f VectAdd(vect3f a, vect3f b)
{
	return vect3f(a.x + b.x, a.y + b.y, a.z + b.z);
}

vect3f VectAdd(vect3f v, float s)
{
	return vect3f(v.x + s, v.y + s, v.z + s);
}

vect3f VectMultiply(vect3f a, vect3f b)
{
	return vect3f(a.x * b.x, a.y * b.y, a.z * b.z);
}

vect3f VectMultiply(vect3f v, float s)
{
	return vect3f(v.x * s, v.y * s, v.z * s);
}
