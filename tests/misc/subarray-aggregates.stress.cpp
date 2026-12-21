#include "test-utils.h"
#include "misc/subarray-aggregates.h"

using ll = long long;

template <class Op>
void check(const vector<ll>& a, Op op, int max_runs) {
    SubarrayAggregates<ll, Op> sa(op);
    for (int r = 1; r <= (int)a.size(); r++) {
        sa.push(a[r - 1]);
        CHECK_EQ(sa.r, r);
        CHECK(!sa.runs.empty() && sa.runs[0].first == 0);
        CHECK((int)sa.runs.size() <= max_runs);
        for (int k = 0; k < (int)sa.runs.size(); k++) {
            CHECK(sa.runs[k].first < sa.run_end(k));
            if (k > 0) CHECK(sa.runs[k - 1].second != sa.runs[k].second);  // maximal runs
            for (int l = sa.runs[k].first; l < sa.run_end(k); l++) {
                ll v = a[l];
                for (int i = l + 1; i < r; i++) v = op(v, a[i]);
                CHECK_EQ(sa.runs[k].second, v);
            }
        }
        CHECK_EQ(sa.run_end((int)sa.runs.size() - 1), r);
    }
}

int main() {
    auto op_or = [](ll x, ll y) { return x | y; };
    auto op_and = [](ll x, ll y) { return x & y; };
    auto op_gcd = [](ll x, ll y) { return gcd(x, y); };
    for (ll it = 0; it < test::iters(3000); it++) {
        int n = test::rand_int(1, 40);
        ll c = it % 2 ? 7 : (1LL << 40);
        auto a = test::rand_vec(n, 0LL, c);
        check(a, op_or, 42);
        check(a, op_and, 42);
        for (auto& x : a) x = x % 1000 + 1;
        if (it % 3 == 0)  // powers of two make long divisor chains
            for (auto& x : a) x = 1LL << test::rand_int(0, 20);
        check(a, op_gcd, 22);
    }
    // count subarrays with gcd exactly 1
    vector<ll> a = {6, 10, 15, 4, 9};
    SubarrayAggregates<ll, decltype(op_gcd)> sa(op_gcd);
    ll ones = 0;
    for (ll x : a) {
        sa.push(x);
        for (int k = 0; k < (int)sa.runs.size(); k++)
            if (sa.runs[k].second == 1) ones += sa.run_end(k) - sa.runs[k].first;
    }
    ll brute = 0;
    for (size_t l = 0; l < a.size(); l++) {
        ll g = 0;
        for (size_t r = l; r < a.size(); r++) brute += (g = gcd(g, a[r])) == 1;
    }
    CHECK_EQ(ones, brute);
    test::pass();
}
