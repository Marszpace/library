#include "test-utils.h"
#include "math/modint.h"

// Reference: exact arithmetic in __int128, reduced at the end.
long long ref_mod(__int128 x, long long m) {
    __int128 r = x % m;
    return (long long)(r < 0 ? r + m : r);
}

template <unsigned int M>
void test_mod() {
    using mint = Mint<M>;
    const long long m = M;
    static_assert(mint::mod() == M);

    // Construction from many integer types, including extremes and negatives.
    CHECK_EQ(mint(-1).val(), (unsigned)ref_mod(-1, m));
    CHECK_EQ(mint(LLONG_MIN).val(), (unsigned)ref_mod(LLONG_MIN, m));
    CHECK_EQ(mint(LLONG_MAX).val(), (unsigned)ref_mod(LLONG_MAX, m));
    CHECK_EQ(mint(ULLONG_MAX).val(), (unsigned)ref_mod((__int128)ULLONG_MAX, m));
    CHECK_EQ(mint(INT_MIN).val(), (unsigned)ref_mod(INT_MIN, m));
    CHECK_EQ(mint((short)-7).val(), (unsigned)ref_mod(-7, m));
    CHECK_EQ(mint((unsigned char)200).val(), (unsigned)ref_mod(200, m));
    __int128 big = (__int128)LLONG_MIN * 1000003;
    CHECK_EQ(mint(big).val(), (unsigned)ref_mod(big, m));

    // Edge values near the modulus.
    vector<long long> special = {0, 1, 2, m - 1, m - 2, m, m + 1, -m, 2 * m - 1};

    for (long long it = 0; it < test::iters(20000); it++) {
        long long x = it < 81 ? special[it % 9] : test::rand_int(-(1LL << 62), 1LL << 62);
        long long y = it < 81 ? special[it / 9] : test::rand_int(-(1LL << 62), 1LL << 62);
        if (test::rand_int(0, 3) == 0) y = test::rand_int(-5LL, 5LL);
        mint a = x, b = y;
        long long rx = ref_mod(x, m), ry = ref_mod(y, m);

        CHECK(a.val() < M);
        CHECK_EQ((long long)a.val(), rx);
        CHECK_EQ((long long)(a + b).val(), ref_mod((__int128)rx + ry, m));
        CHECK_EQ((long long)(a - b).val(), ref_mod((__int128)rx - ry, m));
        CHECK_EQ((long long)(a * b).val(), ref_mod((__int128)rx * ry, m));
        CHECK_EQ((long long)(-a).val(), ref_mod(-rx, m));
        CHECK_EQ(a == b, rx == ry);
        CHECK_EQ(a != b, rx != ry);

        mint c = a;
        c += b;
        CHECK_EQ(c, a + b);
        c = a;
        c -= b;
        CHECK_EQ(c, a - b);
        c = a;
        c *= b;
        CHECK_EQ(c, a * b);
        c = a;
        CHECK_EQ(++c, a + 1);
        CHECK_EQ(c--, a + 1);
        CHECK_EQ(c, a);
        CHECK_EQ(--c, a - 1);
        CHECK_EQ(c++, a - 1);
        CHECK_EQ(c, a);

        // Inverse / division exactly when gcd(b, m) == 1.
        if (gcd(ry, m) == 1) {
            CHECK_EQ(b * b.inv(), mint(1));
            CHECK_EQ(a / b * b, a);
            c = a;
            c /= b;
            CHECK_EQ(c, a / b);
        }

        // pow against repeated multiplication (small k) and against pow splitting (large k).
        int k = test::rand_int(0, 20);
        mint slow = 1;
        for (int i = 0; i < k; i++) slow *= a;
        CHECK_EQ(a.pow(k), slow);
        long long k1 = test::rand_int(0LL, 1LL << 40), k2 = test::rand_int(0LL, 1LL << 40);
        CHECK_EQ(a.pow(k1 + k2), a.pow(k1) * a.pow(k2));
    }

    // Stream I/O round trip, including negative input.
    stringstream ss("-5 123456789012");
    mint p, q;
    ss >> p >> q;
    CHECK_EQ(p, mint(-5));
    CHECK_EQ(q, mint(123456789012LL));
    ostringstream os;
    os << p;
    CHECK_EQ(os.str(), to_string(ref_mod(-5, m)));
}

// constexpr use must work (e.g. precomputed constants).
static_assert(Mint<7>(3) * Mint<7>(5) == Mint<7>(1));
static_assert(Mint<998244353>(3).pow(998244352) == Mint<998244353>(1));
static_assert(Mint<10>(3).inv() == Mint<10>(7));

int main() {
    test_mod<998244353>();
    test_mod<1000000007>();
    test_mod<2147483647>();  // largest allowed modulus (2^31 - 1)
    test_mod<1000000000>();  // composite: inv only for coprime values
    test_mod<12>();
    test_mod<2>();
    test_mod<1>();
    test::pass();
}
