#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "math/gauss-mod.h"
#include "math/gauss-mod2.h"
#include "test-utils.h"

// gauss-mod over Mint<2> is the reference.
using F2 = Mint<2>;

vector<vector<F2>> to_field(const BitMatrix& a) {
    vector<vector<F2>> r(a.n, vector<F2>(a.m));
    for (int i = 0; i < a.n; i++)
        for (int j = 0; j < a.m; j++) r[i][j] = (int)a.get(i, j);
    return r;
}

BitMatrix rand_bits(int n, int m, int density) {  // density in percent
    BitMatrix a(n, m);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (test::rand_int(0, 99) < density) a.set(i, j, 1);
    return a;
}

vector<bool> mul(const BitMatrix& a, const vector<bool>& x) {
    vector<bool> y(a.n, false);
    for (int i = 0; i < a.n; i++)
        for (int j = 0; j < a.m; j++)
            if (a.get(i, j) && x[j]) y[i] = !y[i];
    return y;
}

int main() {
    // BitMatrix basics
    {
        BitMatrix a(3, 130);
        a.set(1, 129, 1), a.set(1, 64, 1), a.flip(2, 0);
        CHECK(a.get(1, 129) && a.get(1, 64) && a.get(2, 0) && !a.get(0, 0));
        a.set(1, 64, 0), a.flip(2, 0);
        CHECK(!a.get(1, 64) && !a.get(2, 0));
        a.swap_rows(0, 1);
        CHECK(a.get(0, 129) && !a.get(1, 129));
    }
    for (int it = 0; it < test::iters(1500); it++) {
        int big = it % 10 == 0;
        int n = (int)test::rand_int(0, big ? 150 : 8), m = (int)test::rand_int(0, big ? 150 : 8);
        int density = (int)test::rand_int(1, 99);
        BitMatrix a = rand_bits(n, m, density);
        auto af = to_field(a);
        int r = matrix_rank(af);
        CHECK_EQ(rank_mod2(a), r);

        BitMatrix e = a;
        vector<int> piv = row_reduce_mod2(e);
        auto ef = af;
        CHECK((piv == row_reduce(ef)));
        CHECK((to_field(e) == ef));  // RREF is unique

        vector<bool> b(n);
        for (int i = 0; i < n; i++) b[i] = test::rand_int(0, 1);
        if (it % 2) {
            vector<bool> x0(m);
            for (int j = 0; j < m; j++) x0[j] = test::rand_int(0, 1);
            b = mul(a, x0);
        }
        vector<F2> bf(n);
        for (int i = 0; i < n; i++) bf[i] = (int)b[i];
        auto ref = solve_linear(af, bf);
        auto sol = solve_linear_mod2(a, b);
        CHECK_EQ(sol.has_value(), ref.has_value());
        if (sol) {
            CHECK((mul(a, sol->x) == b));
            CHECK_EQ((int)sol->kernel.size(), m - r);
            BitMatrix ker((int)sol->kernel.size(), m);
            for (int k = 0; k < (int)sol->kernel.size(); k++) {
                CHECK((mul(a, sol->kernel[k]) == vector<bool>(n, false)));
                for (int j = 0; j < m; j++) ker.set(k, j, sol->kernel[k][j]);
            }
            CHECK_EQ(rank_mod2(ker), m - r);
        }

        BitMatrix sq = rand_bits(n, n, density);
        auto sqf = to_field(sq);
        F2 det = determinant(sqf);
        CHECK_EQ(determinant_mod2(sq), (int)det.val());
        auto inv = inverse_mod2(sq);
        auto inv_ref = matrix_inverse(sqf);
        CHECK_EQ(inv.has_value(), inv_ref.has_value());
        if (inv) CHECK((to_field(*inv) == *inv_ref));

        int k = (int)test::rand_int(0, big ? 150 : 8);
        BitMatrix p = rand_bits(m, k, density);
        BitMatrix c = matrix_product_mod2(a, p);
        auto pf = to_field(p);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < k; j++) {
                F2 s = 0;
                for (int t = 0; t < m; t++) s += af[i][t] * pf[t][j];
                CHECK_EQ((int)c.get(i, j), (int)s.val());
            }
    }
    test::pass();
}
