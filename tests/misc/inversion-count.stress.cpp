#include "test-utils.h"
#include "misc/inversion-count.h"

using ll = long long;

template <class T>
ll brute(const vector<T>& a) {
    ll c = 0;
    for (size_t i = 0; i < a.size(); i++)
        for (size_t j = i + 1; j < a.size(); j++) c += a[j] < a[i];
    return c;
}

int main() {
    for (ll it = 0; it < test::iters(20000); it++) {
        int n = test::rand_int(0, 70);
        ll c = it % 3 == 0 ? 2 : it % 3 == 1 ? 30 : 1000000000000LL;
        auto a = test::rand_vec(n, -c, c);
        if (it % 9 == 0) sort(a.begin(), a.end());
        if (it % 9 == 1) sort(a.rbegin(), a.rend());
        CHECK_EQ(count_inversions(a), brute(a));
    }
    vector<string> s = {"b", "a", "c", "a", "b"};
    CHECK_EQ(count_inversions(s), brute(s));
    vector<double> d = {0.5, -1.25, 3, 0.5};
    CHECK_EQ(count_inversions(d), 2LL);
    // fully reversed, the maximum n (n - 1) / 2
    int n = 300000;
    vector<int> rev(n);
    iota(rev.rbegin(), rev.rend(), 0);
    CHECK_EQ(count_inversions(rev), (ll)n * (n - 1) / 2);
    CHECK_EQ(count_inversions(vector<int>(n, 7)), 0LL);
    test::pass();
}
