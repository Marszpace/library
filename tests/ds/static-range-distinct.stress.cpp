#include "test-utils.h"
#include "ds/static-range-distinct.h"

int main() {
    for (long long it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(0, 30), v = test::rand_int(0, 1) ? 3 : 1000000000;
        auto a = test::rand_vec(n, -v, v);
        int q = test::rand_int(0, 30);
        vector<pair<int, int>> qs(q);
        for (auto& [l, r] : qs) {
            l = test::rand_int(0, n), r = test::rand_int(0, n);
            if (l > r) swap(l, r);
        }
        auto got = static_range_distinct(a, qs);
        CHECK_EQ((int)got.size(), q);
        for (int i = 0; i < q; i++) {
            auto [l, r] = qs[i];
            CHECK_EQ(got[i], (int)set<int>(a.begin() + l, a.begin() + r).size());
        }
    }
    test::pass();
}
