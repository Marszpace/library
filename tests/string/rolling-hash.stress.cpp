#include "test-utils.h"
#include "string/rolling-hash.h"

int main() {
    using ull = unsigned long long;
    // mul against __int128
    for (int it = 0; it < 100000; it++) {
        ull a = test::rand_int(0ULL, RollingHash::MOD - 1), b = test::rand_int(0ULL, RollingHash::MOD - 1);
        CHECK_EQ(RollingHash::mul(a, b), (ull)((unsigned __int128)a * b % RollingHash::MOD));
    }
    CHECK_EQ(RollingHash::mul(RollingHash::MOD - 1, RollingHash::MOD - 1), 1ULL);
    for (long long it = 0; it < test::iters(2000); it++) {
        int n = test::rand_int(0, 30), sigma = test::rand_int(1, 3);
        string s(n, 'a');
        for (auto& c : s) c = char('a' + test::rand_int(0, sigma - 1));
        RollingHash h(s);
        for (int k = 0; k < 30; k++) {
            int a = test::rand_int(0, n), b = test::rand_int(a, n);
            int c = test::rand_int(0, n), d = test::rand_int(c, n);
            bool same = s.substr(a, b - a) == s.substr(c, d - c);
            CHECK_EQ(h.get(a, b) == h.get(c, d), same);
            // concat matches the hash of the concatenated string
            string t = s.substr(a, b - a) + s.substr(c, d - c);
            RollingHash ht(t);
            CHECK_EQ(RollingHash::concat(h.get(a, b), h.get(c, d), d - c), ht.get(0, (int)t.size()));
            if (n > 0) {
                int i = test::rand_int(0, n - 1), j = test::rand_int(0, (int)t.size());
                int l = 0;
                while (i + l < n && j + l < (int)t.size() && s[i + l] == t[j + l]) l++;
                CHECK_EQ(RollingHash::lcp(h, i, ht, j), l);
            }
        }
    }
    // equal strings hash equal across instances and container types
    string s = "hello";
    vector<int> v(s.begin(), s.end());
    CHECK_EQ(RollingHash(s).get(1, 4), RollingHash(v).get(1, 4));
    // negative chars / values work
    string neg = {char(-1), char(-2), char(-1)};
    RollingHash hn(neg);
    CHECK_EQ(hn.get(0, 1), hn.get(2, 3));
    CHECK(hn.get(0, 1) != hn.get(1, 2));
    test::pass();
}
