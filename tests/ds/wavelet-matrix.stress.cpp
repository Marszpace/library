#include "test-utils.h"
#include "ds/wavelet-matrix.h"

int main() {
    for (long long it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(0, 30);
        int v = test::rand_int(0, 2) == 0 ? 2 : test::rand_int(1, 1000000000);
        auto a = test::rand_vec(n, -v, v);
        WaveletMatrix<int> wm(a);
        for (int k = 0; k < 30; k++) {
            int l = test::rand_int(0, n), r = test::rand_int(0, n);
            if (l > r) swap(l, r);
            vector<int> s(a.begin() + l, a.begin() + r);
            sort(s.begin(), s.end());
            int x = test::rand_int(0, 1) && n ? a[test::rand_int(0, n - 1)] : test::rand_int(-v - 1, v + 1);
            int y = test::rand_int(-v - 1, v + 1);
            if (r > l) {
                int kk = test::rand_int(0, r - l - 1);
                CHECK_EQ(wm.kth_smallest(l, r, kk), s[kk]);
                CHECK_EQ(wm.kth_largest(l, r, kk), s[r - l - 1 - kk]);
            }
            int less = int(lower_bound(s.begin(), s.end(), x) - s.begin());
            int leq = int(upper_bound(s.begin(), s.end(), x) - s.begin());
            CHECK_EQ(wm.count_less(l, r, x), less);
            CHECK_EQ(wm.frequency(l, r, x), leq - less);
            int in_range = 0;
            for (int e : s) in_range += x <= e && e < y;
            CHECK_EQ(wm.count(l, r, x, y), in_range);
            optional<int> prv = less ? optional<int>(s[less - 1]) : nullopt;
            optional<int> nxt = less < (int)s.size() ? optional<int>(s[less]) : nullopt;
            CHECK(wm.prev_value(l, r, x) == prv);
            CHECK(wm.next_value(l, r, x) == nxt);
        }
    }
    WaveletMatrix<string> ws({"b", "a", "c", "a"});
    CHECK_EQ(ws.kth_smallest(0, 4, 1), string("a"));
    CHECK_EQ(ws.frequency(1, 4, "a"), 2);
    test::pass();
}
