#include "test-utils.h"
#include "number-theory/quotient-table.h"

int main() {
    vector<long long> ns;
    for (long long n = 1; n <= 3000; n++) ns.push_back(n);
    for (long long k = 1; k <= 100000; k++) ns.push_back(k * k), ns.push_back(max(1LL, k * k - 1)), k += k / 3;
    for (int it = 0; it < test::iters(200); it++) ns.push_back(test::rand_int(1LL, it % 50 ? (long long)1e8 : (long long)1e12));
    for (long long n : ns) {
        QuotientTable<long long> t(n);
        CHECK(t.sq * t.sq <= n && (t.sq + 1) * (t.sq + 1) > n);
        auto keys = t.keys();
        CHECK_EQ((long long)keys.size(), t.size());
        CHECK(is_sorted(keys.begin(), keys.end()));
        CHECK(adjacent_find(keys.begin(), keys.end()) == keys.end());
        if (n <= 3000) {  // exactly {n / i}
            set<long long> want;
            for (long long i = 1; i <= n; i++) want.insert(n / i);
            CHECK(vector<long long>(want.begin(), want.end()) == keys);
        } else {
            for (long long v : keys) CHECK_EQ(n / (n / v), v);  // each key is a quotient
        }
        if (n > (long long)1e10) continue;
        for (long long v : keys) t[v] = v;  // distinct slots
        for (long long v : keys) CHECK_EQ(t[v], v);
    }
    test::pass();
}
