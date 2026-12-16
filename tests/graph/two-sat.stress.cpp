#include "test-utils.h"
#include "graph/two-sat.h"

int main() {
    for (long long it = 0; it < test::iters(5000); it++) {
        int n = test::rand_int(1, 8);
        // constraints as predicates on the assignment (a bitmask), for the brute force
        vector<function<bool(int)>> cons;
        TwoSat ts(n);
        int k = test::rand_int(0, 12);
        for (int i = 0; i < k; i++) {
            int type = test::rand_int(0, 9);
            int a = test::rand_int(0, n - 1), b = test::rand_int(0, n - 1);
            bool va = test::rand_int(0, 1), vb = test::rand_int(0, 1);
            if (type <= 5) {
                ts.either(a, va, b, vb);
                cons.push_back([=](int x) { return bool(x >> a & 1) == va || bool(x >> b & 1) == vb; });
            } else if (type <= 7) {
                ts.implies(a, va, b, vb);
                cons.push_back([=](int x) { return bool(x >> a & 1) != va || bool(x >> b & 1) == vb; });
            } else if (type == 8) {
                ts.set(a, va);
                cons.push_back([=](int x) { return bool(x >> a & 1) == va; });
            } else {
                vector<pair<int, bool>> lits;
                int cnt = test::rand_int(0, 4);
                for (int j = 0; j < cnt; j++) lits.push_back({test::rand_int(0, n - 1), test::rand_int(0, 1)});
                ts.at_most_one(lits);
                cons.push_back([=](int x) {
                    int c = 0;
                    for (auto [v, val] : lits) c += bool(x >> v & 1) == val;
                    return c <= 1;
                });
            }
        }
        bool brute = false;
        for (int x = 0; x < (1 << n) && !brute; x++) {
            bool ok = true;
            for (auto& c : cons) ok = ok && c(x);
            brute = ok;
        }
        bool got = ts.solve();
        CHECK_EQ(got, brute);
        if (got) {
            int x = 0;
            for (int i = 0; i < n; i++) x |= int(ts.value[i]) << i;
            for (auto& c : cons) CHECK(c(x));
        }
    }
    test::pass();
}
