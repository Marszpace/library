#include "test-utils.h"
#include "geometry/closest-pair.h"

using ll = long long;

template <class T>
T brute(const vector<Point<T>>& pts) {
    T best = numeric_limits<T>::max();
    for (size_t i = 0; i < pts.size(); i++)
        for (size_t j = 0; j < i; j++) best = min(best, (pts[i] - pts[j]).norm2());
    return best;
}

int main() {
    using P = Point<ll>;
    for (ll it = 0; it < test::iters(5000); it++) {
        ll c = it % 4 == 0 ? 2 : it % 4 == 1 ? 30 : it % 4 == 2 ? 1000 : 1000000000;
        int n = test::rand_int(2, it % 5 == 0 ? 4 : 150);
        vector<P> pts(n);
        for (auto& p : pts) p = P(test::rand_int(-c, c), test::rand_int(-c, c));
        if (it % 7 == 0)  // on a vertical or horizontal line
            for (auto& p : pts) (it % 2 ? p.x : p.y) = 7;
        auto [i, j] = closest_pair(pts);
        CHECK(0 <= i && i < n && 0 <= j && j < n && i != j);
        CHECK_EQ((pts[i] - pts[j]).norm2(), brute(pts));
    }
    // floating coordinates
    for (ll it = 0; it < test::iters(1000); it++) {
        int n = test::rand_int(2, 100);
        vector<Point<double>> pts(n);
        for (auto& p : pts) p = Point<double>(test::rand_real(-100, 100), test::rand_real(-100, 100));
        auto [i, j] = closest_pair(pts);
        CHECK(i != j);
        CHECK(fabs((pts[i] - pts[j]).norm2() - brute(pts)) < 1e-9);
    }
    // large inputs: many duplicates, a dense grid, extreme coordinates
    {
        vector<P> pts(200000, P(5, -5));
        auto [i, j] = closest_pair(pts);
        CHECK(i != j);
    }
    {
        vector<P> pts;
        for (int x = 0; x < 400; x++)
            for (int y = 0; y < 400; y++) pts.push_back(P(x * 3, y * 3));
        pts.push_back(P(601, 602));
        auto [i, j] = closest_pair(pts);
        CHECK_EQ((pts[i] - pts[j]).norm2(), 2LL);
    }
    {
        vector<P> pts;
        for (int k = 0; k < 100000; k++)
            pts.push_back(P(test::rand_int(-1000000000LL, 1000000000LL), test::rand_int(-1000000000LL, 1000000000LL)));
        pts.push_back(P(-1000000000, -1000000000));
        pts.push_back(P(1000000000, 1000000000));
        auto [i, j] = closest_pair(pts);
        CHECK(i != j);
        CHECK(closest_pair(vector<P>{P(-1000000000, -1000000000), P(1000000000, 1000000000)}) ==
              (pair<int, int>{0, 1}));
    }
    test::pass();
}
