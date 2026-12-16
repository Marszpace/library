#include "test-utils.h"
#include "misc/coordinate-compression.h"

int main() {
    for (long long it = 0; it < test::iters(5000); it++) {
        int n = test::rand_int(0, 30);
        auto a = test::rand_vec<long long>(n, -10, 10);
        if (it % 3 == 0) a = test::rand_vec<long long>(n, LLONG_MIN, LLONG_MAX);
        CoordCompress<long long> cc(a);
        set<long long> s(a.begin(), a.end());
        vector<long long> distinct(s.begin(), s.end());
        CHECK_EQ(cc.size(), (int)distinct.size());
        for (int i = 0; i < cc.size(); i++) CHECK_EQ(cc[i], distinct[i]);
        auto b = cc.compress(a);
        for (int i = 0; i < n; i++) {
            CHECK_EQ(cc[b[i]], a[i]);
            CHECK_EQ(b[i], (int)distance(s.begin(), s.find(a[i])));
        }
        for (int q = 0; q < 20; q++) {
            long long x = test::rand_int(-12LL, 12LL);
            int less = 0, leq = 0;
            for (long long v : distinct) less += v < x, leq += v <= x;
            CHECK_EQ(cc.lower(x), less);
            CHECK_EQ(cc.upper(x), leq);
        }
    }
    // Incremental use with strings.
    CoordCompress<string> cs;
    for (string w : {"pear", "apple", "fig", "apple"}) cs.add(w);
    cs.build();
    CHECK_EQ(cs.size(), 3);
    CHECK_EQ(cs.index("fig"), 1);
    test::pass();
}
