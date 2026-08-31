#pragma once
#include <cmath>
struct FVector
{
	float x, y, z;
	FVector(float _x = 0, float _y = 0, float _z = 0) : x(_x), y(_y), z(_z) {}
};

inline FVector operator+(const FVector& a, const FVector& b)
{
    return FVector(a.x + b.x, a.y + b.y, a.z + b.z);
}
inline FVector operator-(const FVector& a, const FVector& b)
{
    return FVector(a.x - b.x, a.y - b.y, a.z - b.z);
}
inline FVector operator*(const FVector& v, float s)
{
    return FVector(v.x * s, v.y * s, v.z * s);
}
inline FVector operator/(const FVector& v, float s)
{
    return FVector(v.x / s, v.y / s, v.z / s);
}
inline FVector& operator+=(FVector& a, const FVector& b)
{
    a.x += b.x; a.y += b.y; a.z += b.z;
    return a;
}
inline FVector& operator-=(FVector& a, const FVector& b)
{
    a.x -= b.x; a.y -= b.y; a.z -= b.z;
    return a;
}
inline FVector& operator*=(FVector& v, float s)
{
    v.x *= s; v.y *= s; v.z *= s;
    return v;
}
inline float Dot(const FVector& a, const FVector& b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}
inline float LengthSqr(const FVector& v)
{
    return Dot(v, v);
}
inline float Length(const FVector& v)
{
    return sqrtf(LengthSqr(v));
}
inline FVector Normalize(const FVector& v)
{
    float len = Length(v);
    return (len > 0.0f) ? v / len : FVector(0.0f, 0.0f, 0.0f);
}