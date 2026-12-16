#include "test-utils.h"
#include "string/suffix-array.h"

template <class S>
void check(const S& s) {
    int n = (int)s.size();
    SuffixArray sf(s);
    vector<int> sa(n);
    iota(sa.begin(), sa.end(), 0);
    sort(sa.begin(), sa.end(), [&](int a, int b) {
        return lexicographical_compare(s.begin() + a, s.end(), s.begin() + b, s.end());
    });
    CHECK_EQ(sf.sa, sa);
    for (int i = 0; i < n; i++) CHECK_EQ(sf.rank[sa[i]], i);
    auto naive_lcp = [&](int a, int b) {
        int k = 0;
        while (a + k < n && b + k < n && s[a + k] == s[b + k]) k++;
        return k;
    };
    CHECK_EQ((int)sf.lcp.size(), max(n - 1, 0));
    for (int i = 0; i + 1 < n; i++) CHECK_EQ(sf.lcp[i], naive_lcp(sa[i], sa[i + 1]));
    for (int k = 0; k < 20 && n > 0; k++) {
        int a = test::rand_int(0, n - 1), b = test::rand_int(0, n - 1);
        CHECK_EQ(sf.lcp_query(a, b), naive_lcp(a, b));
    }
}

int main() {
    for (long long it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(0, 40), sigma = test::rand_int(1, 3);
        string s(n, 'a');
        for (auto& c : s) c = char('a' + test::rand_int(0, sigma - 1));
        check(s);
        vector<long long> v(n);
        for (auto& x : v) x = test::rand_int(-2, 2) * (long long)1e17;
        check(v);
    }
    check(string(2000, 'z'));  // all equal: needs every doubling round
    string fib = "a", prev = "b";
    while (fib.size() < 3000) {
        string next = fib + prev;
        prev = fib, fib = next;
    }
    check(fib);
    test::pass();
}
