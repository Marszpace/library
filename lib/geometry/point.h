/**
 * Title: 2D Point / Vector
 * Description: Point<T> for exact (long long, __int128) or floating (long double)
 *   coordinates. sgn compares with GEO_EPS for floating types and exactly otherwise; all
 *   geometry files use it, so this is the one place to tune the tolerance.
 * Usage:
 *   using P = Point<long long>;
 *   P a(1, 2), b(3, -1);
 *   a + b;  a - b;  a * 2;  a / 2;  -a;  a == b;  a < b;   // < is (x, y) lexicographic
 *   a.dot(b);  a.cross(b);  a.norm2();  a.abs();  a.arg();  a.perp();   // perp: (-y, x)
 *   orientation(a, b, c);        // +1 if a -> b -> c turns left (CCW), -1 right, 0 collinear
 *   sort(v.begin(), v.end(), polar_cmp<long long>);       // by atan2 in (-pi, pi]; (0,0) has angle 0
 *   Point<long double> q(1, 0);  q.rotate(M_PI / 2);
 * Complexity: O(1) per operation.
 * Notes: For long long, cross/dot of differences need |coordinate| <= ~1e9 (products 4e18);
 *   use __int128 beyond that. abs/arg/rotate compute in long double.
 */
#pragma once

constexpr long double GEO_EPS = 1e-9;

template <class T>
int sgn(T x) {
    if constexpr (is_floating_point_v<T>) return (x > GEO_EPS) - (x < -GEO_EPS);
    else return (x > 0) - (x < 0);
}

template <class T>
struct Point {
    T x = 0, y = 0;
    Point() = default;
    Point(T x_, T y_) : x(x_), y(y_) {}

    Point operator+(const Point& o) const { return {x + o.x, y + o.y}; }
    Point operator-(const Point& o) const { return {x - o.x, y - o.y}; }
    Point operator*(T k) const { return {x * k, y * k}; }
    Point operator/(T k) const { return {x / k, y / k}; }
    Point operator-() const { return {-x, -y}; }
    bool operator==(const Point& o) const { return sgn(x - o.x) == 0 && sgn(y - o.y) == 0; }
    bool operator!=(const Point& o) const { return !(*this == o); }
    bool operator<(const Point& o) const { return sgn(x - o.x) != 0 ? x < o.x : sgn(y - o.y) < 0; }

    T dot(const Point& o) const { return x * o.x + y * o.y; }
    T cross(const Point& o) const { return x * o.y - y * o.x; }
    T norm2() const { return x * x + y * y; }
    long double abs() const { return hypotl((long double)x, (long double)y); }
    long double arg() const { return atan2l((long double)y, (long double)x); }
    Point perp() const { return {-y, x}; }
    Point rotate(long double a) const {  // counterclockwise by a radians (floating T)
        long double c = cosl(a), s = sinl(a);
        return {T(x * c - y * s), T(x * s + y * c)};
    }

    friend ostream& operator<<(ostream& os, const Point& p) { return os << p.x << ' ' << p.y; }
    friend istream& operator>>(istream& is, Point& p) { return is >> p.x >> p.y; }
};

template <class T>
int orientation(const Point<T>& a, const Point<T>& b, const Point<T>& c) {
    return sgn((b - a).cross(c - a));
}

// arg(a) < arg(b) with arguments in (-pi, pi]. Classes in increasing angle: lower half plane,
// positive x-axis (and the origin), upper half plane, negative x-axis. Within a class all
// angles are less than pi apart, so the cross product decides.
template <class T>
bool polar_cmp(const Point<T>& a, const Point<T>& b) {
    auto cls = [](const Point<T>& p) {
        if (sgn(p.y) < 0) return 0;
        if (sgn(p.y) == 0) return sgn(p.x) >= 0 ? 1 : 3;
        return 2;
    };
    int ca = cls(a), cb = cls(b);
    if (ca != cb) return ca < cb;
    return sgn(a.cross(b)) > 0;
}
