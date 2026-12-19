#include "test-utils.h"
#include "math/modint.h"
#include "poly/bostan-mori.h"

using mint = Mint<998244353>;

int main() {
    for (int it = 0; it < test::iters(300); it++) {
        int d = (int)test::rand_int(1, it % 10 ? 8 : 60);
        vector<mint> a(d), c(d);
        for (auto& x : a) x = (int)test::rand_int(0, 998244352);
        for (auto& x : c) x = (int)test::rand_int(0, it % 4 ? 998244352 : 2);
        int len = (int)test::rand_int(1, 1500);
        vector<mint> seq(a);  // direct expansion
        while ((int)seq.size() < len) {
            mint v = 0;
            for (int j = 1; j <= d; j++) v += c[j - 1] * seq[seq.size() - j];
            seq.push_back(v);
        }
        for (int q = 0; q < 6; q++) {
            unsigned long long k = test::rand_int(0, len - 1);
            CHECK_EQ(linear_recurrence_kth(a, c, k), seq[k]);
            int m = (int)test::rand_int(0, len - (int)k);
            auto ts = linear_recurrence_terms(a, c, k, m);
            CHECK(ts == vector<mint>(seq.begin() + k, seq.begin() + k + m));
        }
        // generic P/Q and the coefficient window of 1/Q
        vector<mint> P(test::rand_int(0, 12)), Q(test::rand_int(1, 12));
        for (auto& x : P) x = (int)test::rand_int(0, 998244352);
        for (auto& x : Q) x = (int)test::rand_int(0, 998244352);
        if (Q[0] == mint(0)) Q[0] = 1;
        auto invq = fps_inv(Q, 3000);
        auto pq = convolution(P, invq);
        for (int q = 0; q < 5; q++) {
            unsigned long long k = test::rand_int(0, 2000);
            CHECK_EQ(bostan_mori(P, Q, k), k < pq.size() ? pq[k] : mint(0));
            int len2 = (int)test::rand_int(0, 999);
            auto w = inverse_coefficients_range(Q, k, len2);
            CHECK(w == vector<mint>(invq.begin() + k, invq.begin() + k + len2));
        }
    }
    // huge k: Fibonacci, F_(2^60) via the doubling identity is consistent with two windows
    vector<mint> a{0, 1}, c{1, 1};
    unsigned long long k = 1ULL << 60;
    auto ts = linear_recurrence_terms(a, c, k, 3);
    CHECK_EQ(ts[2], ts[0] + ts[1]);
    CHECK_EQ(linear_recurrence_kth(a, c, k + 1), ts[1]);
    auto f2k = linear_recurrence_kth(a, c, 2 * k), fk1 = linear_recurrence_kth(a, c, k - 1);
    CHECK_EQ(f2k, ts[0] * (fk1 * 2 + ts[0]));  // F_2k = F_k (2 F_(k-1) + F_k)
    test::pass();
}
