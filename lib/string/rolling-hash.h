/**
 * Title: Rolling Hash (mod 2^61 - 1)
 * Description: Polynomial hash with a random base modulo the Mersenne prime 2^61 - 1, so
 *   anti-hash tests cannot target it. All instances share the base, so hashes of different
 *   strings compare. A collision of two fixed different strings of length L has probability
 *   at most L / 2^61.
 * Usage:
 *   RollingHash h(s);                         // s: string or vector<int>
 *   h.get(l, r);                              // hash of s[l, r)
 *   RollingHash::concat(h.get(a, b), h.get(c, d), d - c);  // hash of s[a, b) + s[c, d)
 *   RollingHash::lcp(h, i, g, j);             // LCP of s[i..] and t[j..], g = RollingHash(t)
 * Complexity: build O(n); get, concat O(1); lcp O(log n).
 * Notes: Elements are mapped to [1, 2^61 - 2] by their unsigned value, so distinct values
 *   below 2^61 - 2 never collide as single characters.
 */
#pragma once
#include <cassert>

struct RollingHash {
    using ull = unsigned long long;
    static constexpr ull MOD = (1ULL << 61) - 1;

    static ull mul(ull a, ull b) {
        unsigned __int128 t = (unsigned __int128)a * b;
        ull r = (ull)(t >> 61) + (ull)(t & MOD);  // 2^61 = 1 (mod MOD)
        return r >= MOD ? r - MOD : r;
    }
    static ull add(ull a, ull b) { return a + b >= MOD ? a + b - MOD : a + b; }
    static ull sub(ull a, ull b) { return a >= b ? a - b : a + MOD - b; }
    static ull base() {
        static const ull b = mt19937_64(chrono::steady_clock::now().time_since_epoch().count())() %
                                 (MOD - (1 << 20)) + (1 << 20);
        return b;
    }
    static ull pw(int k) {  // base^k, from a shared table that grows on demand
        static vector<ull> p = {1};
        while ((int)p.size() <= k) p.push_back(mul(p.back(), base()));
        return p[k];
    }

    int n;
    vector<ull> h;  // h[i] = hash of s[0, i) = sum s[j] * base^(i - 1 - j)

    template <class S>
    RollingHash(const S& s) : n((int)s.size()), h(n + 1, 0) {
        using U = make_unsigned_t<decay_t<decltype(s[0])>>;
        pw(n);
        for (int i = 0; i < n; i++) h[i + 1] = add(mul(h[i], base()), (ull)(U)s[i] % (MOD - 1) + 1);
    }

    ull get(int l, int r) const {
        assert(0 <= l && l <= r && r <= n);
        return sub(h[r], mul(h[l], pw(r - l)));
    }
    static ull concat(ull left, ull right, int right_len) { return add(mul(left, pw(right_len)), right); }

    static int lcp(const RollingHash& a, int i, const RollingHash& b, int j) {
        int lo = 0, hi = min(a.n - i, b.n - j);  // answer in [lo, hi]
        while (lo < hi) {
            int mid = lo + (hi - lo + 1) / 2;
            if (a.get(i, i + mid) == b.get(j, j + mid)) lo = mid;
            else hi = mid - 1;
        }
        return lo;
    }
};
