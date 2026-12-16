#include "test-utils.h"
#include "math/dynamic-modint.h"

long long ref_mod(__int128 x, long long m) {
    __int128 r = x % m;
    return (long long)(r < 0 ? r + m : r);
}

void test_mod(unsigned int M) {
    using dm = DynamicMint<0>;
    dm::set_mod(M);
    const long long m = M;
    CHECK_EQ((long long)dm::mod(), m);
    CHECK_EQ((long long)dm(LLONG_MIN).val(), ref_mod(LLONG_MIN, m));
    CHECK_EQ((long long)dm(ULLONG_MAX).val(), ref_mod((__int128)ULLONG_MAX, m));
    CHECK_EQ((long long)dm((__int128)LLONG_MIN * 999).val(), ref_mod((__int128)LLONG_MIN * 999, m));
    vector<long long> special = {0, 1, m - 1, m - 2, m / 2, m / 2 + 1};
    for (long long it = 0; it < test::iters(20000); it++) {
        long long x = it < 36 ? special[it % 6] : test::rand_int(-(1LL << 62), 1LL << 62);
        long long y = it < 36 ? special[it / 6] : test::rand_int(-(1LL << 62), 1LL << 62);
        dm a = x, b = y;
        long long rx = ref_mod(x, m), ry = ref_mod(y, m);
        CHECK_EQ((long long)a.val(), rx);
        CHECK_EQ((long long)(a + b).val(), ref_mod((__int128)rx + ry, m));
        CHECK_EQ((long long)(a - b).val(), ref_mod((__int128)rx - ry, m));
        CHECK_EQ((long long)(a * b).val(), ref_mod((__int128)rx * ry, m));
        CHECK_EQ((long long)(-a).val(), ref_mod(-rx, m));
        if (gcd(ry, m) == 1) {
            CHECK(b * b.inv() == dm(1));
            CHECK(a / b * b == a);
        }
        long long k = test::rand_int(0LL, 1LL << 40), k2 = test::rand_int(0LL, 1LL << 40);
        CHECK(a.pow(k + k2) == a.pow(k) * a.pow(k2));
        dm c = a;
        CHECK(++c == a + 1);
        CHECK(c-- == a + 1);
        CHECK(c == a);
    }
}

int main() {
    for (unsigned int M : {998244353u, 1000000007u, 2147483647u, 1000000000u, 2u, 1u, 3u, 65536u})
        test_mod(M);
    for (int it = 0; it < 50; it++) test_mod((unsigned)test::rand_int(1, INT_MAX));
    // Independent moduli with different IDs.
    DynamicMint<1>::set_mod(7);
    DynamicMint<2>::set_mod(11);
    CHECK_EQ((DynamicMint<1>(5) * 3).val(), 1u);
    CHECK_EQ((DynamicMint<2>(5) * 3).val(), 4u);
    stringstream ss("-1");
    DynamicMint<1> r;
    ss >> r;
    CHECK_EQ(r.val(), 6u);
    test::pass();
}
