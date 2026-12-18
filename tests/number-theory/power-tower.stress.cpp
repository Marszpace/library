#include "test-utils.h"
#include "number-theory/power-tower.h"

// Independent reference: exponents are reduced with the actual pre-period and period of
// a^k mod m, found by simulation (no Euler theorem).
ull capped_tower(const vector<ull>& a, int i, ull cap) {
    if (i == (int)a.size()) return 1;
    ull e = capped_tower(a, i + 1, cap), v = 1;
    for (ull j = 0; j < e; j++) {
        v = v * a[i];
        if (v >= cap || a[i] <= 1) {
            if (a[i] == 0) return 0;
            if (a[i] == 1) return 1;
            return cap;
        }
    }
    return min(v, cap);
}
ull brute(const vector<ull>& a, int i, ull m) {
    if (i == (int)a.size()) return 1 % m;
    const ull CAP = 1000000;
    ull e = capped_tower(a, i + 1, CAP);
    ull b = a[i] % m;
    if (e < CAP) {
        ull r = 1 % m;
        for (ull j = 0; j < e; j++) r = r * b % m;
        return r;
    }
    // b^0, b^1, ... first repeat: b^mu = b^(mu + lambda)
    map<ull, ull> seen;
    ull cur = 1 % m, k = 0;
    while (!seen.count(cur)) seen[cur] = k++, cur = cur * b % m;
    ull mu = seen[cur], lambda = k - mu;
    ull r_exp = mu + ((brute(a, i + 1, lambda) + lambda - mu % lambda) % lambda);  // e = r_exp (mod lambda), e >= mu
    ull r = 1 % m;
    for (ull j = 0; j < r_exp; j++) r = r * b % m;
    return r;
}

int main() {
    CHECK_EQ(power_tower({}, 7), 1ULL);
    CHECK_EQ(power_tower({}, 1), 0ULL);
    CHECK_EQ(tetration(0, 0, 10), 1ULL);
    for (long long it = 0; it < test::iters(3000); it++) {
        int k = test::rand_int(0, 6);
        vector<ull> a(k);
        for (auto& x : a) x = (ull)test::rand_int(0, it % 2 ? 3 : 12);
        ull m = (ull)test::rand_int(1, 1000);
        CHECK_EQ(power_tower(a, m), brute(a, 0, m));
        ull t = (ull)test::rand_int(0, 4), b = (ull)test::rand_int(0, 40);
        CHECK_EQ(tetration(t, b, m), brute(vector<ull>(b, t), 0, m));
    }
    // truncation: very tall towers agree with slightly shorter ones of the same parity
    for (long long it = 0; it < test::iters(200); it++) {
        ull a = (ull)test::rand_int(0, 10), m = (ull)test::rand_int(1LL, (long long)1e18);
        ull b = (ull)test::rand_int(300LL, (long long)1e9);
        CHECK_EQ(tetration(a, b, m), power_tower(vector<ull>(300 + b % 2, a), m));
    }
    test::pass();
}
