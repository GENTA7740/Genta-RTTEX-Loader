#pragma once


#include <algorithm>
#include <cmath>


#pragma pack(push, 8)

// VECTOR 2
template <class T>
class CL_Vec2
{
public:
	CL_Vec2() : x(T(0)), y(T(0)) {}
	
	CL_Vec2(const T& _x, const T& _y) : x(_x), y(_y) {};
	
	inline CL_Vec2<T>& operator = (const CL_Vec2<T>& from)
	{
		x = from.x, y = from.y;
		return *this;
	}

	inline bool operator == (const CL_Vec2<T>& from)
	{
		return x == from.x && y == from.y;
	}
	
	T x{}, y{};

	template <class TT>
	inline TT& to() { return *(TT*)this; }
	inline CL_Vec2<T> Normalize() { assert(y != T{ 0 }); return { x / y, 1.f }; }
};

template <class T>
inline CL_Vec2<T> operator+ (const CL_Vec2<T>& l, const CL_Vec2<T>& r)
{
	return {
		l.x + r.x,
		l.y + r.y
	};
}

template <class T>
inline CL_Vec2<T> operator- (const CL_Vec2<T>& l, const CL_Vec2<T>& r)
{
	return {
		l.x - r.x,
		l.y - r.y
	};
}

template <class T>
inline CL_Vec2<T> operator* (const CL_Vec2<T>& l, const CL_Vec2<T>& r)
{
	return {
		l.x * r.x,
		l.y * r.y
	};
}


typedef CL_Vec2<float> CL_Vec2f;
typedef CL_Vec2<int> CL_Vec2i;


inline float CL_Vec2f_EulerDistance(const CL_Vec2f& l, const CL_Vec2f& r)
{
	return std::hypotf(l.x - r.x, l.y - r.y);
}

inline float CL_Vec2f_MaximumLinearDistance(const CL_Vec2f& l, const CL_Vec2f& r)
{
	return std::max(std::fabs(l.x - r.x), std::fabs(l.y - r.y));
}

// VECTOR 3
template <class T>
class CL_Vec3
{
public:
	T x{}, y{}, z{};
	CL_Vec3(const T& xx = T(0), const T& yy = T(0), const T& zz = T(0)) : x(xx), y(yy), z(zz)
	{ }

	
};

typedef CL_Vec3<float> CL_Vec3f;
typedef CL_Vec3<int> CL_Vec3i;


// RECT
template <class T>
class CL_Rect
{
public:
	T x{}, y{}, z{}, w{};
	CL_Rect(const T& xx = T(0), const T& yy = T(0), const T& zz = T(0), const T& ww = T(0)) : x(xx), y(yy), z(zz), w(ww)
	{ }
	
};

typedef CL_Rect<float> CL_Rectf;


// MAT

template <class T>
class CL_Mat4
{
public:
	T mat[4][4];

};

typedef CL_Mat4<float> CL_Mat4f;


#pragma pack(pop)








