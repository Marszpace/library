#include "test-utils.h"
#include "geometry/angle.h"

using ll = long long;
using A = Angle<ll>;

long double value(const A& a) {
    long double t = atan2l((long double)a.y, (long double)a.x);
    if (t < 0) t += 2 * M_PIl;
    return t + 2 * M_PIl * a.turns;
}

bool same_direction(const A& a, const A& b) { return a.x * b.y == a.y * b.x && a.x * b.x + a.y * b.y > 0; }

A rand_angle(ll c) {
    while (true) {
        ll x = test::rand_int(-c, c), y = test::rand_int(-c, c);
        if (x != 0 || y != 0) return A(x, y, test::rand_int(-2, 2));
    }
}

int main() {
    for (ll it = 0; it < test::iters(200000); it++) {
        ll c = it % 2 ? 2 : 1000;
        A a = rand_angle(c), b = rand_angle(c);
        // exact comparisons agree with atan2 whenever the values are clearly apart
        bool eq = a.turns == b.turns && same_direction(a, b);
        CHECK_EQ(a == b, eq);
        if (!eq) CHECK_EQ(a < b, value(a) < value(b));
        CHECK_EQ(a.half(), value(a.within_turn()) >= M_PIl - 1e-15L);
        // rotations
        CHECK(fabsl(value(a.rot90()) - value(a) - M_PIl / 2) < 1e-9);
        CHECK(fabsl(value(a.rot180()) - value(a) - M_PIl) < 1e-9);
        CHECK(fabsl(value(a.full_turn()) - value(a) - 2 * M_PIl) < 1e-9);
        // sum and difference keep track of turns
        CHECK(fabsl(value(a + b) - value(a) - value(b)) < 1e-9);
        CHECK(fabsl(value(a - b) - (value(a) - value(b))) < 1e-9);
        CHECK(a - b + b == a);
        // segment seen from the origin
        if (a.x * b.y != a.y * b.x || a.x * b.x + a.y * b.y > 0) {
            auto [from, to] = angular_range(Point<ll>(a.x, a.y), Point<ll>(b.x, b.y));
            long double span = value(to) - value(from);
            CHECK(span >= -1e-12 && span < M_PIl);
            CHECK(from.turns == 0 && to.turns <= 1);
        }
    }
    // axis directions and the wrap point
    A e(1, 0), n(0, 1), w(-1, 0), s(0, -1);
    CHECK(e < n && n < w && w < s && s < e.full_turn());
    CHECK(e.rot90() == n && n.rot90() == w && w.rot90() == s && s.rot90() == e.full_turn());
    CHECK(s + n == e.full_turn());
    CHECK(e - n == A(0, -1, -1));
    test::pass();
}
