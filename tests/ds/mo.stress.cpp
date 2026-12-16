#include "test-utils.h"
#include "ds/mo.h"

int main() {
    for (long long it = 0; it < test::iters(2000); it++) {
        int n = test::rand_int(0, 40), q = test::rand_int(0, 40);
        auto a = test::rand_vec(n, 0, 5);
        vector<pair<int, int>> qs(q);
        for (auto& [l, r] : qs) {
            l = test::rand_int(0, n), r = test::rand_int(0, n);
            if (l > r) swap(l, r);
        }
        deque<int> window;  // indices in the window, in order
        vector<int> cnt(6, 0);
        int distinct = 0;
        auto add = [&](int i) { distinct += cnt[a[i]]++ == 0; };
        auto rem = [&](int i) { distinct -= --cnt[a[i]] == 0; };
        vector<int> ans(q, -1);
        mo(
            n, qs,
            [&](int i) {
                CHECK(window.empty() ? true : i == window.front() - 1);
                window.push_front(i), add(i);
            },
            [&](int i) {
                CHECK(window.empty() ? true : i == window.back() + 1);
                window.push_back(i), add(i);
            },
            [&](int i) {
                CHECK(!window.empty() && i == window.front());
                window.pop_front(), rem(i);
            },
            [&](int i) {
                CHECK(!window.empty() && i == window.back());
                window.pop_back(), rem(i);
            },
            [&](int k) {
                auto [l, r] = qs[k];
                CHECK_EQ((int)window.size(), r - l);
                if (l < r) CHECK(window.front() == l && window.back() == r - 1);
                ans[k] = distinct;
            });
        for (int k = 0; k < q; k++) {
            auto [l, r] = qs[k];
            CHECK_EQ(ans[k], (int)set<int>(a.begin() + l, a.begin() + r).size());
        }
    }
    // Hilbert order is a bijection on the grid.
    set<long long> seen;
    for (int x = 0; x < 16; x++)
        for (int y = 0; y < 16; y++) seen.insert(hilbert_order(x, y, 4));
    CHECK_EQ((int)seen.size(), 256);
    CHECK_EQ(*seen.rbegin(), 255LL);
    test::pass();
}
