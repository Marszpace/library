#include "test-utils.h"
#include "number-theory/discrete-root.h"

int main() {
    vector<ull> small;
    for (ull p = 2; p < 40; p++)
        if (is_prime(p)) small.push_back(p);
    for (ull p : small)  // exhaustive, k = 0 .. p + 1
        for (ull k = 0; k <= p + 1; k++)
            for (ull a = 0; a < p; a++) {
                vector<ull> roots;
                for (ull x = 0; x < p; x++)
                    if (mod_pow(x, k, p) == a) roots.push_back(x);  // mod_pow(0, 0) = 1
                CHECK_EQ(kth_roots_mod(k, a, p), roots);
                long long x = kth_root_mod(k, a, p);
                CHECK_EQ(x != -1, !roots.empty());
                if (x != -1) CHECK(binary_search(roots.begin(), roots.end(), (ull)x));
            }
    for (long long it = 0; it < test::iters(400); it++) {  // big primes, planted roots
        // k sharing big prime factors with p - 1 forces BSGS of ~sqrt(q): keep p small then
        // (debug-mode binary search is linear); the LC test covers large inputs
        bool share = it % 3 == 0;
        ull p = (ull)test::rand_int(2LL, share ? (long long)1e7 : it % 4 ? (long long)1e9 : (long long)1e12);
        while (!is_prime(p)) p++;
        ull k = (ull)test::rand_int(0LL, (long long)1e9);
        if (share) k = (p - 1) / max<ull>(1, (ull)test::rand_int(1, 6)) * test::rand_int(1, 3);
        ull b = (ull)test::rand_int(0LL, (long long)p - 1);
        ull a = it % 2 ? mod_pow(b, k, p) : (ull)test::rand_int(0LL, (long long)p - 1);
        long long x = kth_root_mod(k, a, p);
        if (it % 2) CHECK(x != -1);
        if (x != -1) CHECK_EQ(mod_pow((ull)x, k, p), a);
        else if (k && a) CHECK(mod_pow(a, (p - 1) / gcd(k, p - 1), p) != 1);
        if (a && p <= (ull)1e7) {  // a full log runs BSGS on the largest prime of p - 1
            ull r = (ull)primitive_root(p), t = discrete_log_primitive(r, a, p);
            CHECK(t < p - 1);
            CHECK_EQ(mod_pow(r, t, p), a);
        }
    }
    test::pass();
}
