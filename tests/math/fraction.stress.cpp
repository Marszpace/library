#include <bits/stdc++.h>
using namespace std;
#include "math/fraction.h"
#include "math/gauss-mod.h"
#include "math/characteristic-polynomial.h"
#include "test-utils.h"

using ll = long long;
using Frac = Fraction<ll>;

ll rnd(ll lo, ll hi) { return test::rand_int(lo, hi); }

// exact value check: f == p / q
bool equals(const Frac& f, __int128 p, __int128 q) {
    if (q < 0) p = -p, q = -q;
    return (__int128)f.num * q == p * f.den;
}

ll floor_div(ll a, ll b) { return a / b - ((a % b != 0) && ((a < 0) != (b < 0))); }

int main() {
    for (int it = 0; it < test::iters(20000); it++) {
        ll lim = it % 3 == 0 ? 1000000 : 20;
        ll an = rnd(-lim, lim), ad = rnd(-lim, lim), bn = rnd(-lim, lim), bd = rnd(-lim, lim);
        if (ad == 0) ad = 1;
        if (bd == 0) bd = -1;
        Frac a(an, ad), b(bn, bd);
        // normalized
        CHECK(a.den > 0 && std::gcd(a.num, a.den) == 1);
        CHECK(equals(a, an, ad));
        CHECK(equals(a + b, (__int128)an * bd + (__int128)bn * ad, (__int128)ad * bd));
        CHECK(equals(a - b, (__int128)an * bd - (__int128)bn * ad, (__int128)ad * bd));
        CHECK(equals(a * b, (__int128)an * bn, (__int128)ad * bd));
        if (bn != 0) CHECK(equals(a / b, (__int128)an * bd, (__int128)ad * bn));
        CHECK(equals(-a, -an, ad));
        // order: sign of a - b
        __int128 diff = (__int128)an * bd * ((ll)ad * bd > 0 ? 1 : -1) - (__int128)bn * ad * ((ll)ad * bd > 0 ? 1 : -1);
        CHECK_EQ(a < b, diff < 0);
        CHECK_EQ(a == b, diff == 0);
        CHECK_EQ(a > b, diff > 0);
        CHECK_EQ(a <= b, diff <= 0);
        // floor / ceil
        ll fl = floor_div(an, ad), cl = -floor_div(-an, ad);
        CHECK_EQ(a.floor(), fl);
        CHECK_EQ(a.ceil(), cl);
        CHECK(fabs((double)a - (double)an / (double)ad) < 1e-9);
    }
    // as a field in gauss-mod / characteristic-polynomial: exact integer determinants
    for (int it = 0; it < test::iters(300); it++) {
        int n = (int)rnd(0, 5);
        vector<vector<Frac>> a(n, vector<Frac>(n));
        vector<vector<ll>> ai(n, vector<ll>(n));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) ai[i][j] = rnd(-5, 5), a[i][j] = ai[i][j];
        vector<int> perm(n);
        iota(perm.begin(), perm.end(), 0);
        ll det = 0;
        do {
            ll term = 1;
            for (int i = 0; i < n; i++) term *= ai[i][perm[i]];
            int inv = 0;
            for (int i = 0; i < n; i++)
                for (int j = i + 1; j < n; j++) inv += perm[i] > perm[j];
            det += inv % 2 ? -term : term;
        } while (next_permutation(perm.begin(), perm.end()));
        CHECK((determinant(a) == Frac(det)));
        auto inv = matrix_inverse(a);
        CHECK_EQ(inv.has_value(), det != 0);
        if (inv)
            for (int i = 0; i < n; i++)
                for (int j = 0; j < n; j++) {
                    Frac s = 0;
                    for (int k = 0; k < n; k++) s += a[i][k] * (*inv)[k][j];
                    CHECK((s == Frac(i == j)));
                }
        auto p = characteristic_polynomial(a);
        CHECK((p[0] == Frac(n % 2 ? -det : det)));
    }
    test::pass();
}
