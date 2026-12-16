#include "test-utils.h"
#include "ds/monotone-queue.h"

int main() {
    for (long long it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(0, 30), k = test::rand_int(1, 32);
        auto a = test::rand_vec(n, -3, 3);
        auto mn = sliding_window(a, k);
        auto mx = sliding_window(a, k, greater<int>());
        auto idx = sliding_window_index(a, k);
        int cnt = max(0, n - k + 1);
        CHECK_EQ((int)mn.size(), cnt);
        CHECK_EQ((int)idx.size(), cnt);
        for (int i = 0; i < cnt; i++) {
            auto b = a.begin() + i, e = a.begin() + i + k;
            CHECK_EQ(mn[i], *min_element(b, e));
            CHECK_EQ(mx[i], *max_element(b, e));
            CHECK_EQ(idx[i], int(min_element(b, e) - a.begin()));  // leftmost minimum
        }
    }
    test::pass();
}
