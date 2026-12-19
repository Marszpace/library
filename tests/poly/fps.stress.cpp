#include "test-utils.h"
#include "math/modint.h"
#include "poly/fps.h"

using mint = Mint<998244353>;

vector<mint> rand_poly(int n) {
    vector<mint> a(n);
    for (auto& x : a) x = (int)test::rand_int(0, 998244352);
    return a;
}

vector<mint> mul_trunc(const vector<mint>& a, const vector<mint>& b, int n) {
    vector<mint> c(n, 0);
    for (int i = 0; i < (int)a.size() && i < n; i++)
        for (int j = 0; j < (int)b.size() && i + j < n; j++) c[i + j] += a[i] * b[j];
    return c;
}

int main() {
    for (int it = 0; it < test::iters(400); it++) {
        int n = (int)test::rand_int(0, it % 10 ? 40 : 600);
        auto a = rand_poly(max(1, (int)test::rand_int(1, n + 3)));
        if (a[0] == mint(0)) a[0] = 1;
        // inv: a * inv = 1
        auto b = fps_inv(a, n);
        CHECK_EQ((int)b.size(), n);
        auto e = mul_trunc(a, b, n);
        for (int i = 0; i < n; i++) CHECK_EQ(e[i], mint(i == 0));
        // log / exp are mutually inverse; exp(log a) = a for a[0] = 1, log of a product adds
        auto a1 = a;
        a1[0] = 1;
        auto l = fps_log(a1, n);
        CHECK_EQ((int)l.size(), n);
        if (n) CHECK_EQ(l[0], mint(0));
        auto back = fps_exp(l, n);
        for (int i = 0; i < n; i++) CHECK_EQ(back[i], i < (int)a1.size() ? a1[i] : mint(0));
        // log derivative: l' * a1 = a1' (mod x^(n-1))
        if (n >= 2) {
            auto lhs = mul_trunc(fps_derivative(l), a1, n - 1), rhs = fps_derivative(a1);
            for (int i = 0; i < n - 1; i++) CHECK_EQ(lhs[i], i < (int)rhs.size() ? rhs[i] : mint(0));
        }
        // pow vs repeated multiplication, with leading zeros
        int lead = (int)test::rand_int(0, 3);
        vector<mint> z(lead, 0);
        z.insert(z.end(), a.begin(), a.end());
        unsigned long long k = test::rand_int(0, 6);
        vector<mint> want(n, 0);
        if (n) want[0] = 1;
        for (unsigned long long t = 0; t < k; t++) want = mul_trunc(want, z, n);
        CHECK(fps_pow(z, k, n) == want);
        if (it % 7 == 0 && n) {  // huge k: zero unless the lowest term is the constant
            auto big = fps_pow(z, (unsigned long long)1e18, n);
            if (lead) CHECK(big == vector<mint>(n, 0));
            if (!lead && n <= 40) {  // binary powering checks the Fermat reduction of c^k
                vector<mint> acc(n, 0), base(z.begin(), z.begin() + min((int)z.size(), n));
                acc[0] = 1;
                for (unsigned long long e = (unsigned long long)1e18; e; e >>= 1) {
                    if (e & 1) acc = mul_trunc(acc, base, n);
                    base = mul_trunc(base, base, n);
                }
                CHECK(big == acc);
            }
        }
        // sqrt of a square (with an even shift) squares back; odd shift has none
        auto s2 = mul_trunc(z, z, n + 2 * lead + 2);
        int m = (int)s2.size();
        auto sq = fps_sqrt(s2, m);
        CHECK(sq.has_value());
        auto chk = mul_trunc(*sq, *sq, m);
        CHECK(chk == s2);
        if (lead % 2 == 1 && n >= lead + 1) CHECK(!fps_sqrt(z, n).has_value());
        if (n) {  // odd shift past the precision: the answer is 0, not "no root"
            vector<mint> w(2 * n + 1, 0);
            w.push_back(3);
            auto ws = fps_sqrt(w, n);
            CHECK(ws.has_value() && *ws == vector<mint>(n, 0));
        }
        // divmod: f = q g + r with deg r < deg g
        auto f = rand_poly((int)test::rand_int(0, 50)), g = rand_poly((int)test::rand_int(1, 30));
        if (g.back() == mint(0)) g.back() = 1;
        auto [q, r] = poly_divmod(f, g);
        CHECK((int)r.size() < (int)g.size());
        auto qg = mul_trunc(q, g, (int)(q.size() + g.size()));
        qg.resize(max(qg.size(), f.size()), 0);
        for (size_t i = 0; i < r.size(); i++) qg[i] += r[i];
        poly_trim(qg);
        auto ft = f;
        poly_trim(ft);
        CHECK(qg == ft);
    }
    vector<mint> nonres{mint(5)};  // 5 is a non-residue mod 998244353 (3 is the generator)
    CHECK(!fps_sqrt(nonres, 3).has_value());
    test::pass();
}
