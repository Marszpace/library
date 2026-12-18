#include "test-utils.h"
#include "string/hash-segtree.h"

int main() {
    for (long long it = 0; it < test::iters(500); it++) {
        int n = test::rand_int(0, 25), k = test::rand_int(1, 3);
        string s(n, 'a');
        for (char& c : s) c = char('a' + test::rand_int(0, k - 1));
        HashSegTree hs(s);
        for (int q = 0; q < 60; q++) {
            if (n && test::rand_int(0, 2) == 0) {
                int i = test::rand_int(0, n - 1);
                s[i] = char('a' + test::rand_int(0, k - 1));
                hs.set(i, s[i]);
            }
            int l = test::rand_int(0, n), r = test::rand_int(0, n);
            if (l > r) swap(l, r);
            RollingHash ref(s);
            CHECK_EQ(hs.get(l, r), ref.get(l, r));
            string sub = s.substr(l, r - l), rev(sub.rbegin(), sub.rend());
            CHECK_EQ(hs.get_rev(l, r), RollingHash(rev).get(0, r - l));
            CHECK_EQ(hs.is_palindrome(l, r), sub == rev);
            int l2 = test::rand_int(0, n - (r - l));
            CHECK_EQ(hs.get(l, r) == hs.get(l2, l2 + (r - l)), sub == s.substr(l2, r - l));
        }
    }
    vector<int> v = {5, 1000000, 5};  // vector<int> values
    HashSegTree hv(v);
    CHECK(hv.is_palindrome(0, 3) && !hv.is_palindrome(1, 3));
    test::pass();
}
