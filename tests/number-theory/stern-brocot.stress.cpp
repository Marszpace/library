#include "test-utils.h"
#include "number-theory/stern-brocot.h"

long long rnd(long long lo, long long hi) { return test::rand_int(lo, hi); }
using F = pair<long long, long long>;

// Step-by-step walk from the root: the path as single moves and the visited nodes.
pair<string, vector<F>> walk(long long a, long long b) {
    F l{0, 1}, r{1, 0};
    string moves;
    vector<F> nodes;
    while (true) {
        F m{l.first + r.first, l.second + r.second};
        nodes.push_back(m);
        __int128 cmp = (__int128)a * m.second - (__int128)m.first * b;
        if (cmp == 0) break;
        if (cmp > 0) moves += 'R', l = m;
        else moves += 'L', r = m;
    }
    return {moves, nodes};
}

string expand(const SbPath& p) {
    string s;
    for (auto [c, k] : p) s += string(k, c);
    return s;
}

int main() {
    for (long long a = 1; a <= 40; a++)
        for (long long b = 1; b <= 40; b++) {
            if (gcd(a, b) != 1) continue;
            auto [moves, nodes] = walk(a, b);
            SbPath p = sb_encode(a, b);
            CHECK_EQ(expand(p), moves);
            for (size_t i = 1; i < p.size(); i++) CHECK(p[i].first != p[i - 1].first);
            CHECK(sb_decode(p) == F(a, b));
            auto [lo, hi] = sb_range(a, b);
            // bounds: adjacent fractions around a/b, and a/b is their mediant
            CHECK((__int128)hi.first * lo.second - (__int128)lo.first * hi.second == 1);
            CHECK(F(lo.first + hi.first, lo.second + hi.second) == F(a, b));
            for (long long k = 0; k <= (long long)moves.size() + 1; k++) {
                auto g = sb_ancestor(k, a, b);
                if (k < (long long)nodes.size()) CHECK(g && *g == nodes[k]);
                else CHECK(!g);
            }
            long long c = rnd(1, 40), d = rnd(1, 40), g = gcd(c, d);
            c /= g, d /= g;
            auto other = walk(c, d).second;
            size_t common = 0;
            while (common < nodes.size() && common < other.size() && nodes[common] == other[common]) common++;
            CHECK(sb_lca(a, b, c, d) == nodes[common - 1]);
        }
    for (int it = 0; it < test::iters(3000); it++) {  // big fractions: round trips
        long long a = rnd(1, (long long)1e18), b = rnd(1, (long long)1e18), g = gcd(a, b);
        a /= g, b /= g;
        SbPath p = sb_encode(a, b);
        CHECK(sb_decode(p) == F(a, b));
        long long depth = 0;
        for (auto [c, k] : p) depth += k;
        CHECK(sb_ancestor(depth, a, b) == optional<F>(F(a, b)));
        CHECK(!sb_ancestor(depth + 1, a, b));
        CHECK(sb_lca(a, b, a, b) == F(a, b));
    }
    for (int it = 0; it < test::iters(2000); it++) {  // fraction_binary_search vs all fractions
        long long n = rnd(1, 30), x = rnd(1, 40), y = rnd(1, 40);
        bool strict = it % 2;  // pred: p/q > x/y, or p/q >= x/y
        auto pred = [&](long long p, long long q) { return strict ? p * y > x * q : p * y >= x * q; };
        F no{0, 1}, yes{1, 0};
        for (long long p = 1; p <= n; p++)
            for (long long q = 1; q <= n; q++) {
                if (gcd(p, q) != 1) continue;
                if (pred(p, q)) {
                    if (p * yes.second < yes.first * q) yes = {p, q};
                } else if (p * no.second > no.first * q) {
                    no = {p, q};
                }
            }
        auto [lo, hi] = fraction_binary_search(pred, n);
        CHECK(lo == no);
        CHECK(hi == yes);
    }
    test::pass();
}
