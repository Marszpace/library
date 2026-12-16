// pb_ds turns on O(n)-per-operation self checks under _GLIBCXX_DEBUG: test without it.
#undef _GLIBCXX_DEBUG
#undef _GLIBCXX_DEBUG_PEDANTIC
#include "test-utils.h"
#include "misc/custom-hash.h"
#include <ext/pb_ds/assoc_container.hpp>

int main() {
    CustomHash h;
    // Deterministic within a run, works for many key types.
    CHECK_EQ(h(42), h(42LL));
    CHECK(h(1) != h(2));
    CHECK_EQ(h(make_pair(1, 2)), h(make_pair(1, 2)));
    CHECK(h(make_pair(1, 2)) != h(make_pair(2, 1)));
    CHECK(h(string("ab")) != h(string("ba")));
    for (long long it = 0; it < test::iters(200); it++) {
        unordered_map<long long, long long, CustomHash> um;
        __gnu_pbds::gp_hash_table<long long, long long, CustomHash> gp;
        unordered_set<pair<int, int>, CustomHash> us;
        map<long long, long long> ref;
        set<pair<int, int>> ref_set;
        int q = test::rand_int(1, 500);
        for (int i = 0; i < q; i++) {
            long long k = it % 2 ? test::rand_int(-20LL, 20LL) : test::rand_int(LLONG_MIN, LLONG_MAX);
            long long v = test::rand_int(-5LL, 5LL);
            um[k] += v, gp[k] += v, ref[k] += v;
            pair<int, int> p = {test::rand_int(0, 5), test::rand_int(0, 5)};
            us.insert(p), ref_set.insert(p);
        }
        CHECK_EQ(um.size(), ref.size());
        CHECK_EQ(gp.size(), ref.size());
        for (auto [k, v] : ref) CHECK(um[k] == v && gp[k] == v);
        CHECK_EQ(us.size(), ref_set.size());
    }
    // Keys that are multiples of a large power of two (the classic anti-hash pattern)
    // must still spread over many buckets.
    unordered_set<long long, CustomHash> s;
    s.reserve(1 << 16);
    for (long long i = 0; i < 50000; i++) s.insert(i << 20);
    size_t maxb = 0;
    for (size_t b = 0; b < s.bucket_count(); b++) maxb = max(maxb, s.bucket_size(b));
    CHECK(maxb < 20);
    test::pass();
}
