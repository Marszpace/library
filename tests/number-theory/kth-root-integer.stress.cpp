#include "test-utils.h"
#include "number-theory/kth-root-integer.h"

using ull = unsigned long long;

bool pow_le_brute(ull x, int k, ull a) {
    unsigned __int128 r = 1;
    for (int i = 0; i < k; i++) {
        r *= x;
        if (r > a) return false;
    }
    return true;
}

void check(ull a, int k) {
    ull r = kth_root_floor(a, k);
    CHECK(pow_le_brute(r, k, a));
    if (r != ULLONG_MAX) CHECK(!pow_le_brute(r + 1, k, a));
}

int main() {
    for (ull a = 0; a <= 3000; a++)
        for (int k = 1; k <= 66; k++) check(a, k);
    for (int k = 1; k <= 64; k++) {
        check(ULLONG_MAX, k);
        check(ULLONG_MAX - 1, k);
        for (ull x = 2; x < 100000; x++) {  // exact powers and their neighbours
            unsigned __int128 p = 1;
            bool ok = true;
            for (int i = 0; i < k && ok; i++) ok = (p *= x) <= ULLONG_MAX;
            if (!ok) break;
            check((ull)p, k), check((ull)p - 1, k);
            if ((ull)p != ULLONG_MAX) check((ull)p + 1, k);
            if (k == 2 && x > 3000) x += x / 7;  // squares: thin out
        }
    }
    for (int it = 0; it < test::iters(100000); it++)
        check(test::rng()() >> test::rand_int(0, 63), (int)test::rand_int(1, 64));
    test::pass();
}
