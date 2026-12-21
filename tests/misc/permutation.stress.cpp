#include "test-utils.h"
#include "misc/permutation.h"
#include "math/modint.h"

using ll = long long;
using mint = Mint<998244353>;

vector<int> rand_perm(int n) {
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);
    shuffle(p.begin(), p.end(), test::rng());
    return p;
}

int main() {
    for (ll it = 0; it < test::iters(20000); it++) {
        int n = test::rand_int(0, 12);
        auto p = rand_perm(n), q = rand_perm(n);
        auto r = perm_compose(p, q);
        for (int i = 0; i < n; i++) CHECK_EQ(r[i], p[q[i]]);
        auto inv = perm_inverse(p);
        vector<int> id(n);
        iota(id.begin(), id.end(), 0);
        CHECK_EQ(perm_compose(p, inv), id);
        CHECK_EQ(perm_compose(inv, p), id);
        // power against repeated composition, negative exponents through the inverse
        ll k = test::rand_int(-30LL, 30LL);
        vector<int> want = id;
        for (ll t = 0; t < (k < 0 ? -k : k); t++) want = perm_compose(k < 0 ? inv : p, want);
        CHECK_EQ(perm_power(p, k), want);
        CHECK_EQ(perm_power(p, 1000000000000000000LL + 7), perm_power(p, (1000000000000000000LL + 7) % 27720));
        // cycles: a partition, each from its smallest element and following p
        auto cyc = perm_cycles(p);
        vector<int> seen(n);
        for (auto& c : cyc) {
            CHECK_EQ(c[0], *min_element(c.begin(), c.end()));
            for (size_t i = 0; i < c.size(); i++) CHECK_EQ(p[c[i]], c[(i + 1) % c.size()]), seen[c[i]]++;
        }
        CHECK_EQ(seen, vector<int>(n, 1));
        int inversions = 0;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++) inversions += p[i] > p[j];
        CHECK_EQ(perm_parity(p), inversions % 2);
        // rank: long long and modint agree; unrank inverts it
        ll rk = perm_rank(p);
        CHECK_EQ(perm_rank<mint>(p).val(), (unsigned)(rk % 998244353));
        CHECK_EQ(perm_unrank(n, rk), p);
    }
    // rank against next_permutation order
    for (int n = 0; n <= 7; n++) {
        vector<int> p(n);
        iota(p.begin(), p.end(), 0);
        ll idx = 0;
        do {
            CHECK_EQ(perm_rank(p), idx);
            CHECK_EQ(perm_unrank(n, idx), p);
            idx++;
        } while (next_permutation(p.begin(), p.end()));
    }
    // n = 20 extremes and a large n in a modint
    vector<int> rev(20);
    iota(rev.rbegin(), rev.rend(), 0);
    CHECK_EQ(perm_rank(rev), 2432902008176640000LL - 1);
    CHECK_EQ(perm_unrank(20, 2432902008176640000LL - 1), rev);
    vector<int> big(200000);
    iota(big.rbegin(), big.rend(), 0);
    mint fact = 1;
    for (int i = 1; i <= 200000; i++) fact *= i;
    CHECK_EQ(perm_rank<mint>(big).val(), (fact - 1).val());
    test::pass();
}
