#include <bits/stdc++.h>
using namespace std;
#include "math/montgomery-modint.h"
#include "test-utils.h"

using u128 = unsigned __int128;
using ull = unsigned long long;

template <class MM, class U>
void run(const vector<U>& mods) {
    for (int it = 0; it < test::iters(400); it++) {
        U m = it < (int)mods.size() ? mods[it] : U(test::rng()() | 1);
        if (it >= (int)mods.size() && it % 3 == 0) m = U(test::rand_int(0, 50) * 2 + 1);
        MM::set_mod(m);
        CHECK_EQ(MM::mod(), m);
        for (int q = 0; q < 100; q++) {
            U x = U(test::rng()()) % m, y = U(test::rng()()) % m;
            MM a = x, b = y;
            CHECK_EQ(a.val(), x);
            CHECK_EQ((a + b).val(), U(((u128)x + y) % m));
            CHECK_EQ((a - b).val(), U(((u128)x + m - y) % m));
            CHECK_EQ((a * b).val(), U((u128)x * y % m));
            CHECK_EQ((-a).val(), U((m - x) % m));
            CHECK_EQ(a == b, x == y);
            ull e = test::rng()() % 1000;
            U want = U(1 % m);
            for (ull t = 0; t < e; t++) want = U((u128)want * x % m);
            CHECK_EQ(a.pow(e).val(), want);
            if (std::gcd((ull)x, (ull)m) == 1) {
                CHECK_EQ((a * a.inv()).val(), U(1 % m));
                CHECK_EQ((b / a * a).val(), y);
            }
            // signed and wide constructors
            long long s = (long long)test::rng()();
            __int128 big = ((__int128)s << 40) + 12345;
            __int128 r = (__int128)s % (__int128)m;
            if (r < 0) r += m;
            CHECK_EQ(MM(s).val(), U(r));
            __int128 rb = big % (__int128)m;
            if (rb < 0) rb += m;
            CHECK_EQ(MM(big).val(), U(rb));
            CHECK_EQ(MM(LLONG_MIN).val(), U(((__int128)LLONG_MIN % (__int128)m + m) % m));
        }
    }
}

int main() {
    run<MontMint64<0>, ull>({1, 3, 5, 998244353, 1000000007, (1ULL << 61) - 1, ~0ULL, ~0ULL - 2, (1ULL << 63) + 1});
    run<MontMint32<0>, uint32_t>({1, 3, 998244353, 1000000007, ~0u, (1u << 31) + 1});
    // two moduli side by side
    MontMint64<1>::set_mod(1000000007);
    MontMint64<2>::set_mod(998244353);
    MontMint64<1> a = 10;
    MontMint64<2> b = 10;
    CHECK_EQ(a.pow(18).val(), 49ULL);              // 10^18 mod 1e9+7
    CHECK_EQ(b.pow(18).val(), 1000000000000000000ULL % 998244353);
    test::pass();
}
