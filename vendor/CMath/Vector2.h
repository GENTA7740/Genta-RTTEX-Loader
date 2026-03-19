#pragma once
#include <stdexcept>
#include <cmath>
template<typename T>
struct Vector2 {
    T x = T(0), y = T(0);
    Vector2(T x = T(0), T y = T(0)) : x(x), y(y) {}

    template<typename U>
    Vector2(const Vector2<U>& other)
        : x(static_cast<T>(other.x)), y(static_cast<T>(other.y)) {}

    template<typename U>
    operator Vector2<U>() const {
        return Vector2<U>(static_cast<U>(x), static_cast<U>(y));
    }

    Vector2<T> operator+(const Vector2<T>& other) const {
        return Vector2<T>(x + other.x, y + other.y);
    }

    Vector2<T> operator-(const Vector2<T>& other) const {
        return Vector2<T>(x - other.x, y - other.y);
    }

    Vector2<T> operator*(T scalar) const {
        return Vector2<T>(x * scalar, y * scalar);
    }

    Vector2<T> operator*(const Vector2<T>& other) const {
        return Vector2<T>(x * other.x, y * other.y);
    }
    Vector2<T> operator/(T scalar) const {
        if (scalar == 0) throw std::runtime_error("Division by zero");
        return Vector2<T>(x / scalar, y / scalar);
    }
    Vector2<T> operator/(const Vector2<T>& other) const {
        return Vector2<T>(x / other.x, y / other.y);
    }
    T magnitude() const {
        return std::sqrt(x * x + y * y);
    }
    Vector2<T> normalized() const {
        T mag = magnitude();
        if (mag == 0) return Vector2<T>(0, 0);
        return *this / mag;
    }
    bool operator==(const Vector2<T>& other) const {
        return (x == other.x && y == other.y);
    }

    bool operator!=(const Vector2<T>& other) const {
        return !(*this == other);
    }
    bool isValid() const { return x != -1 && y != -1; }
    static T distance(const Vector2<T>& a, const Vector2<T>& b) {
        return (a - b).magnitude();
    }
    T length() const {
        return static_cast<T>(std::sqrt(x * x + y * y));
    }

};

namespace std {
    template<typename T>
    struct hash<Vector2<T>> {
        std::size_t operator()(const Vector2<T>& v) const {
            return std::hash<T>()(v.x) ^ (std::hash<T>()(v.y) << 1);
        }
    };
}