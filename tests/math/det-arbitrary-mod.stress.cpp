#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "math/gauss-mod.h"
#include "math/det-arbitrary-mod.h"
#include "test-utils.h"

using ll = long long;

ll leibniz_det_mod(const vector<vector<ll>>& a, ll m) {
    int n = (int)a.size();
    vector<int> perm(n);
    iota(perm.begin(), perm.end(), 0);
    __int128 res = 0;
    do {
        __int128 term = 1;
        for (int i = 0; i < n; i++) term = term * (((a[i][perm[i]] % m) + m) % m) % m;
        int inversions = 0;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++) inversions += perm[i] > perm[j];
        res = (res + (inversions % 2 ? m - term : term)) % m;
    } while (next_permutation(perm.begin(), perm.end()));
    return (ll)(res % m);
}

ll rnd(ll lo, ll hi) { return test::rand_int(lo, hi); }

int main() {
    vector<ll> mods{1, 2, 4, 6, 12, 36, 64, 97, 1000, 998244353, 1000000000, (1LL << 32) - 1, 4294967291LL};
    for (int it = 0; it < test::iters(3000); it++) {
        ll m = it % 3 ? mods[it % mods.size()] : rnd(1, it % 2 ? 50 : (1LL << 32) - 1);
        int n = (int)rnd(0, 6);
        vector<vector<ll>> a(n, vector<ll>(n));
        ll hi = it % 4 == 0 ? 3 : m - 1;
        for (auto& row : a)
            for (auto& x : row) x = rnd(-hi, hi);
        if (n >= 2 && it % 5 == 0) a[1] = a[0];  // singular over Z
        CHECK_EQ(determinant_any_mod(a, m), leibniz_det_mod(a, m));
    }
    // larger: agrees with field elimination for a prime
    for (int it = 0; it < test::iters(20); it++) {
        int n = (int)rnd(1, 60);
        vector<vector<ll>> a(n, vector<ll>(n));
        vector<vector<Mint<998244353>>> b(n, vector<Mint<998244353>>(n));
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) a[i][j] = rnd(0, 998244352), b[i][j] = a[i][j];
        CHECK_EQ(determinant_any_mod(a, 998244353), (ll)determinant(b).val());
        // det mod 2^k vs mod 2^32 reduced: consistent across moduli
        ll full = determinant_any_mod(a, 1LL << 31);
        CHECK_EQ(determinant_any_mod(a, 1 << 20), full % (1 << 20));
    }
    test::pass();
}
