// Helpers for stress tests. Not part of the library (never inserted into solutions).
//
//   #include "test-utils.h"
//   int main() {
//       for (int it = 0; it < test::iters(1000); it++) {
//           int n = test::rand_int(1, 50);
//           auto a = test::rand_vec(n, -10, 10);
//           CHECK_EQ(fast(a), brute(a));
//       }
//       test::pass();
//   }
//
// Environment variables:
//   SEED=<n>          replay a run (the seed is printed on every failure)
//   STRESS_SCALE=<x>  multiply all iteration counts (e.g. 10 for a long soak run)
#pragma once
#include <bits/stdc++.h>
using namespace std;

namespace test {

inline unsigned long long seed() {
    static const unsigned long long s = [] {
        const char* env = getenv("SEED");
        return env ? strtoull(env, nullptr, 10)
                   : (unsigned long long)chrono::steady_clock::now().time_since_epoch().count();
    }();
    return s;
}

inline mt19937_64& rng() {
    static mt19937_64 gen(seed());
    return gen;
}

// Iteration count scaled by STRESS_SCALE (default 1).
inline long long iters(long long base) {
    const char* env = getenv("STRESS_SCALE");
    double scale = env ? atof(env) : 1.0;
    return max(1LL, (long long)(base * scale));
}

// Uniform integer in [lo, hi] (inclusive), any standard integer type.
template <class T>
T rand_int(T lo, T hi) {
    assert(lo <= hi);
    return uniform_int_distribution<T>(lo, hi)(rng());
}

inline double rand_real(double lo, double hi) { return uniform_real_distribution<double>(lo, hi)(rng()); }

template <class T>
vector<T> rand_vec(int n, T lo, T hi) {
    vector<T> v(n);
    for (auto& x : v) x = rand_int(lo, hi);
    return v;
}

// Random labelled tree on n vertices (0-based) as an edge list. Mixes shapes:
// uniform random parent, path-like and star-like, so deep and wide cases occur.
inline vector<pair<int, int>> rand_tree(int n) {
    vector<int> perm(n);
    iota(perm.begin(), perm.end(), 0);
    shuffle(perm.begin(), perm.end(), rng());
    int shape = rand_int(0, 2);
    vector<pair<int, int>> edges;
    for (int i = 1; i < n; i++) {
        int p = shape == 0 ? rand_int(0, i - 1) : shape == 1 ? max(0, i - rand_int(1, 2)) : rand_int(0, min(i - 1, 2));
        edges.push_back({perm[p], perm[i]});
    }
    shuffle(edges.begin(), edges.end(), rng());
    return edges;
}

// Random simple graph with n vertices and m edges (0-based); connected if requested.
inline vector<pair<int, int>> rand_graph(int n, int m, bool connected = false) {
    assert(m <= (long long)n * (n - 1) / 2 && (!connected || m >= n - 1));
    set<pair<int, int>> used;
    vector<pair<int, int>> edges;
    auto add = [&](int u, int v) {
        if (u == v || used.count({min(u, v), max(u, v)})) return false;
        used.insert({min(u, v), max(u, v)});
        edges.push_back({u, v});
        return true;
    };
    if (connected) {
        for (auto [u, v] : rand_tree(n)) add(u, v);
    }
    while ((int)edges.size() < m) add(rand_int(0, n - 1), rand_int(0, n - 1));
    shuffle(edges.begin(), edges.end(), rng());
    return edges;
}

// ---- reporting ----

inline string show(__int128 x) {
    if (x == 0) return "0";
    bool neg = x < 0;
    string s;
    unsigned __int128 u = neg ? -(unsigned __int128)x : (unsigned __int128)x;
    for (; u > 0; u /= 10) s += char('0' + int(u % 10));
    if (neg) s += '-';
    return string(s.rbegin(), s.rend());
}

template <class T>
string show(const T& x) {
    if constexpr (requires(ostream& os) { os << x; }) {
        ostringstream ss;
        ss << x;
        return ss.str();
    } else if constexpr (requires { x.begin(); x.end(); }) {
        string s = "[";
        for (const auto& e : x) s += (s.size() > 1 ? ", " : "") + show(e);
        return s + "]";
    } else if constexpr (requires { x.first; x.second; }) {
        return "(" + show(x.first) + ", " + show(x.second) + ")";
    } else {
        return "<unprintable>";
    }
}

[[noreturn]] inline void fail(const char* file, int line, const string& what) {
    fprintf(stderr, "%s:%d: CHECK failed: %s\n  replay with SEED=%llu\n", file, line, what.c_str(), seed());
    fflush(stderr);
    abort();
}

inline void pass() { fprintf(stderr, "ok (SEED=%llu)\n", seed()); }

}  // namespace test

#define CHECK(cond)                                                       \
    do {                                                                  \
        if (!(cond)) test::fail(__FILE__, __LINE__, #cond);               \
    } while (0)

#define CHECK_EQ(a, b)                                                                \
    do {                                                                              \
        /* copies: binding a reference to e.g. (temporary)[i] would dangle */         \
        const auto check_a_ = (a);                                                    \
        const auto check_b_ = (b);                                                    \
        if (!(check_a_ == check_b_))                                                  \
            test::fail(__FILE__, __LINE__,                                            \
                       string(#a " == " #b "\n  left:  ") + test::show(check_a_) +    \
                           "\n  right: " + test::show(check_b_));                     \
    } while (0)

// CHECK with extra context, e.g. CHECK_MSG(ok, "n=" + to_string(n)).
#define CHECK_MSG(cond, msg)                                                         \
    do {                                                                             \
        if (!(cond)) test::fail(__FILE__, __LINE__, string(#cond "\n  ") + (msg));   \
    } while (0)
