/**
 * Title: Anti-Hack Hash (splitmix64)
 * Description: Hash for unordered_map / unordered_set / gp_hash_table that cannot be
 *   attacked with crafted inputs: splitmix64 with a per-run random offset.
 *   Accepts integers, pairs of integers, and strings.
 * Usage:
 *   unordered_map<long long, int, CustomHash> cnt;
 *   unordered_set<pair<int, int>, CustomHash> seen;
 *   cnt.reserve(1 << 20);                      // optional: fewer rehashes
 *   // gp_hash_table (often ~2x faster):
 *   //   #include <ext/pb_ds/assoc_container.hpp>
 *   //   __gnu_pbds::gp_hash_table<long long, int, CustomHash> table;
 * Complexity: O(1) per hash (O(length) for strings).
 */
#pragma once

struct CustomHash {
    static unsigned long long splitmix64(unsigned long long x) {
        x += 0x9e3779b97f4a7c15ULL;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return x ^ (x >> 31);
    }
    static unsigned long long seed() {
        static const unsigned long long s =
            (unsigned long long)chrono::steady_clock::now().time_since_epoch().count();
        return s;
    }

    template <class T>
        requires is_integral_v<T>
    size_t operator()(T x) const {
        return splitmix64((unsigned long long)x + seed());
    }
    template <class A, class B>
    size_t operator()(const pair<A, B>& p) const {
        return splitmix64((*this)(p.first) * 31 + (*this)(p.second));
    }
    size_t operator()(const string& s) const {
        unsigned long long h = seed();
        for (char c : s) h = splitmix64(h ^ (unsigned char)c);
        return h;
    }
};
