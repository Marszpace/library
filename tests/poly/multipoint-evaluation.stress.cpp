#include "test-utils.h"
#include "math/modint.h"
#include "poly/multipoint-evaluation.h"

using mint = Mint<998244353>;

mint horner(const vector<mint>& a, mint x) {
    mint r = 0;
    for (int i = (int)a.size() - 1; i >= 0; i--) r = r * x + a[i];
    return r;
}

int main() {
    for (int it = 0; it < test::iters(150); it++) {
        int n = (int)test::rand_int(0, it % 10 ? 100 : 1500), m = (int)test::rand_int(0, it % 10 ? 100 : 1500);
        vector<mint> f(n), xs(m);
        for (auto& x : f) x = (int)test::rand_int(0, 998244352);
        for (auto& x : xs) x = (int)test::rand_int(0, it % 3 ? 998244352 : 5);  // duplicates
        auto ys = multipoint_evaluation(f, xs);
        CHECK_EQ(ys.size(), xs.size());
        for (int i = 0; i < m; i++) CHECK_EQ(ys[i], horner(f, xs[i]));
        // interpolation through distinct points recovers a polynomial of degree < k
        int k = (int)test::rand_int(1, it % 10 ? 100 : 1000);
        set<unsigned> seen;
        vector<mint> px, py;
        while ((int)px.size() < k) {
            unsigned v = (unsigned)test::rand_int(0, 998244352);
            if (seen.insert(v).second) px.push_back(v);
        }
        vector<mint> g(k);
        for (auto& x : g) x = (int)test::rand_int(0, 998244352);
        for (auto& x : px) py.push_back(horner(g, x));
        CHECK(polynomial_interpolation(px, py) == g);
    }
    test::pass();
}
