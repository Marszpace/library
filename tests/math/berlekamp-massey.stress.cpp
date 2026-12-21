#include <bits/stdc++.h>
using namespace std;
#include "math/modint.h"
#include "math/gauss-mod.h"
#include "math/berlekamp-massey.h"
#include "test-utils.h"

// Minimum order by brute force: the smallest L for which the linear system
// s_i = sum_{j=1..L} c_j s_{i-j} (L <= i < N) is solvable.
template <class T>
int min_order(const vector<T>& s) {
    int n = (int)s.size();
    for (int l = 0; l <= n; l++) {
        vector<vector<T>> a;
        vector<T> b;
        for (int i = l; i < n; i++) {
            vector<T> row(l);
            for (int j = 1; j <= l; j++) row[j - 1] = s[i - j];
            a.push_back(row);
            b.push_back(s[i]);
        }
        if (a.empty() || l == 0) {
            bool ok = true;
            for (int i = l; i < n; i++) ok &= s[i] == T(0);
            if (ok || a.empty()) return l;
            continue;
        }
        if (solve_linear(a, b)) return l;
    }
    return n;
}

template <class T>
void run(unsigned mod) {
    for (int it = 0; it < test::iters(1500); it++) {
        int d = (int)test::rand_int(0, 6), n = (int)test::rand_int(0, 16);
        vector<T> c(d), s(n);
        for (auto& x : c) x = (long long)test::rand_int(0LL, (long long)mod - 1);
        for (int i = 0; i < n; i++) {
            if (i < d || it % 7 == 0) {
                s[i] = (long long)test::rand_int(0LL, (long long)mod - 1);
            } else {
                for (int j = 1; j <= d; j++) s[i] += c[j - 1] * s[i - j];
            }
            if (it % 5 == 0 && test::rand_int(0, 2) == 0) s[i] = 0;
        }
        vector<T> got = berlekamp_massey(s);
        int len = (int)got.size();
        for (int i = len; i < n; i++) {
            T sum = 0;
            for (int j = 1; j <= len; j++) sum += got[j - 1] * s[i - j];
            CHECK(sum == s[i]);
        }
        CHECK_EQ(len, min_order(s));
    }
}

int main() {
    run<Mint<998244353>>(998244353);
    run<Mint<2>>(2);
    run<Mint<3>>(3);
    // Fibonacci from 2 terms of history: order 2, c = {1, 1}
    using mint = Mint<998244353>;
    vector<mint> fib{0, 1};
    for (int i = 2; i < 30; i++) fib.push_back(fib[i - 1] + fib[i - 2]);
    CHECK((berlekamp_massey(fib) == vector<mint>{1, 1}));
    // long random recurrence: recovered from 2d terms
    int d = 300;
    vector<mint> c(d), s(2 * d);
    for (auto& x : c) x = (long long)test::rand_int(0LL, 998244352LL);
    for (int i = 0; i < 2 * d; i++) {
        if (i < d) s[i] = (long long)test::rand_int(0LL, 998244352LL);
        else
            for (int j = 1; j <= d; j++) s[i] += c[j - 1] * s[i - j];
    }
    auto got = berlekamp_massey(s);
    CHECK((int)got.size() <= d);
    if ((int)got.size() == d) CHECK((got == c));
    test::pass();
}
