#include "test-utils.h"
#include "ds/mo-rollback.h"

int main() {
    for (long long it = 0; it < test::iters(2000); it++) {
        int n = test::rand_int(0, 40), q = test::rand_int(0, 40);
        auto a = test::rand_vec(n, -50, 50);
        vector<pair<int, int>> qs(q);
        for (auto& [l, r] : qs) {
            l = test::rand_int(0, n), r = test::rand_int(0, n);
            if (l > r) swap(l, r);
        }
        // Add-only structure: running max plus the set of indices, with an undo log.
        vector<int> log;  // indices added, in order
        vector<char> in(n, 0);
        vector<int> max_hist = {INT_MIN};
        int snap = -1;
        vector<int> ans(q);
        mo_rollback(
            n, qs,
            [&](int i) {
                CHECK(!in[i]);
                in[i] = 1, log.push_back(i), max_hist.push_back(max(max_hist.back(), a[i]));
            },
            [&] { snap = (int)log.size(); },
            [&] {
                CHECK(snap >= 0);
                while ((int)log.size() > snap) in[log.back()] = 0, log.pop_back(), max_hist.pop_back();
                snap = -1;
            },
            [&] {
                for (int i : log) in[i] = 0;
                log.clear(), max_hist = {INT_MIN};
            },
            [&](int k) {
                auto [l, r] = qs[k];
                CHECK_EQ((int)log.size(), r - l);
                for (int i = l; i < r; i++) CHECK(in[i]);
                ans[k] = max_hist.back();
            });
        for (int k = 0; k < q; k++) {
            auto [l, r] = qs[k];
            CHECK_EQ(ans[k], l < r ? *max_element(a.begin() + l, a.begin() + r) : INT_MIN);
        }
    }
    test::pass();
}
