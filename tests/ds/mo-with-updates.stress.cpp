#include "test-utils.h"
#include "ds/mo-with-updates.h"

int main() {
    for (long long it = 0; it < test::iters(2000); it++) {
        int n = test::rand_int(0, 30), u = test::rand_int(0, 20), q = test::rand_int(0, 30);
        auto a = test::rand_vec(n, 0, 5);
        vector<pair<int, int>> upd(u);  // (position, new value)
        for (auto& [p, v] : upd) p = n ? test::rand_int(0, n - 1) : 0, v = test::rand_int(0, 5);
        if (n == 0) u = 0, upd.clear();
        vector<array<int, 3>> qs(q);
        for (auto& [l, r, t] : qs) {
            l = test::rand_int(0, n), r = test::rand_int(0, n), t = test::rand_int(0, u);
            if (l > r) swap(l, r);
        }
        vector<int> cur = a, cnt(6, 0);
        auto mod = upd;  // swapped in place by apply / undo
        int distinct = 0, applied = 0;
        auto add = [&](int i) { distinct += cnt[cur[i]]++ == 0; };
        auto rem = [&](int i) { distinct -= --cnt[cur[i]] == 0; };
        auto flip = [&](int j, int l, int r) {
            auto& [p, v] = mod[j];
            bool inside = l <= p && p < r;
            if (inside) rem(p);
            swap(cur[p], v);
            if (inside) add(p);
        };
        vector<int> ans(q, -1);
        mo_with_updates(
            n, qs, u, add, rem,
            [&](int j, int l, int r) { CHECK_EQ(j, applied); applied++, flip(j, l, r); },
            [&](int j, int l, int r) { CHECK_EQ(j, applied - 1); applied--, flip(j, l, r); },
            [&](int k) { CHECK_EQ(applied, qs[k][2]); ans[k] = distinct; });
        for (int k = 0; k < q; k++) {
            auto [l, r, t] = qs[k];
            vector<int> b = a;
            for (int j = 0; j < t; j++) b[upd[j].first] = upd[j].second;
            CHECK_EQ(ans[k], (int)set<int>(b.begin() + l, b.begin() + r).size());
        }
    }
    test::pass();
}
