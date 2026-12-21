#include "test-utils.h"
#include "geometry/rectangle-union.h"

using ll = long long;

// brute: mark the cells of the compressed grid
ll brute(const vector<array<ll, 4>>& rects) {
    vector<ll> xs, ys;
    for (auto& [l, d, r, u] : rects) xs.push_back(l), xs.push_back(r), ys.push_back(d), ys.push_back(u);
    sort(xs.begin(), xs.end()), xs.erase(unique(xs.begin(), xs.end()), xs.end());
    sort(ys.begin(), ys.end()), ys.erase(unique(ys.begin(), ys.end()), ys.end());
    ll area = 0;
    for (size_t i = 0; i + 1 < xs.size(); i++)
        for (size_t j = 0; j + 1 < ys.size(); j++) {
            bool covered = false;
            for (auto& [l, d, r, u] : rects) covered = covered || (l <= xs[i] && xs[i + 1] <= r && d <= ys[j] && ys[j + 1] <= u);
            if (covered) area += (xs[i + 1] - xs[i]) * (ys[j + 1] - ys[j]);
        }
    return area;
}

int main() {
    for (ll it = 0; it < test::iters(5000); it++) {
        ll c = it % 3 == 0 ? 3 : it % 3 == 1 ? 20 : 1000000000;
        int n = test::rand_int(0, it % 4 == 0 ? 3 : 30);
        vector<array<ll, 4>> rects(n);
        for (auto& [l, d, r, u] : rects) {
            l = test::rand_int(0LL, c), r = test::rand_int(0LL, c), d = test::rand_int(0LL, c), u = test::rand_int(0LL, c);
            if (l > r) swap(l, r);
            if (d > u) swap(d, u);
        }
        CHECK_EQ(rectangle_union_area(rects), brute(rects));
    }
    // the largest area that fits: one full square plus nested copies
    ll M = 1000000000;
    CHECK_EQ(rectangle_union_area({{0, 0, M, M}, {0, 0, M, M}, {1, 1, 2, 2}}), M * M);
    CHECK_EQ(rectangle_union_area({{0, 0, 2, 2}, {1, 1, 3, 3}}), 7LL);
    CHECK_EQ(rectangle_union_area({{0, 0, 0, 5}, {0, 0, 5, 0}}), 0LL);
    test::pass();
}
