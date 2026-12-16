#include "test-utils.h"
#include "ds/weighted-dsu.h"

// Non-commutative test group: permutations of {0..4} under composition.
struct PermGroup {
    using T = array<int, 5>;
    static T id() { return {0, 1, 2, 3, 4}; }
    static T op(const T& a, const T& b) {  // (a * b)(i) = a(b(i))
        T c;
        for (int i = 0; i < 5; i++) c[i] = a[b[i]];
        return c;
    }
    static T inv(const T& a) {
        T c;
        for (int i = 0; i < 5; i++) c[a[i]] = i;
        return c;
    }
};

PermGroup::T rand_perm() {
    PermGroup::T p = PermGroup::id();
    shuffle(p.begin(), p.end(), test::rng());
    return p;
}

template <class G, class Gen>
void run(Gen gen) {
    using T = typename G::T;
    for (long long it = 0; it < test::iters(2000); it++) {
        int n = test::rand_int(1, 12);
        // Hidden ground truth: values a[i]; true facts are a[u] = a[v] * (a[v]^-1 a[u]).
        vector<T> a(n);
        for (auto& x : a) x = gen();
        WeightedDSU<G> d(n);
        vector<int> lab(n);
        iota(lab.begin(), lab.end(), 0);
        for (int k = 0; k < 50; k++) {
            int u = test::rand_int(0, n - 1), v = test::rand_int(0, n - 1);
            T truth = G::op(G::inv(a[v]), a[u]);
            if (test::rand_int(0, 2) > 0) {
                bool lie = test::rand_int(0, 3) == 0;
                T x = lie ? gen() : truth;
                // A lie is accepted only if it joins new sets (then it is consistent);
                // in that case rewrite the truth of u's old set to agree with it.
                bool joined = lab[u] != lab[v];
                bool ok = d.unite(u, v, x);
                if (joined) {
                    CHECK(ok);
                    if (!(x == truth)) {
                        // a[u'] for u' in u's set: multiply on the left by a[v] x a[u]^-1.
                        T fix = G::op(G::op(a[v], x), G::inv(a[u]));
                        int lu = lab[u];
                        for (int w = 0; w < n; w++)
                            if (lab[w] == lu) a[w] = G::op(fix, a[w]);
                    }
                    int lu = lab[u], lv = lab[v];
                    for (int& y : lab)
                        if (y == lu) y = lv;
                } else {
                    CHECK_EQ(ok, x == truth);
                }
            } else {
                CHECK_EQ(d.same(u, v), lab[u] == lab[v]);
                if (lab[u] == lab[v]) CHECK(d.diff(u, v) == truth);
            }
        }
    }
}

int main() {
    run<PotentialAdd<long long>>([] { return test::rand_int(-1000000000LL, 1000000000LL); });
    run<PotentialAdd<long long>>([] { return test::rand_int(-2LL, 2LL); });  // many equal values
    run<PermGroup>(rand_perm);
    test::pass();
}
