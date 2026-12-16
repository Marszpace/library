/**
 * Title: Li Chao Tree
 * Description: Set of lines y = a*x + b (or segments: a line restricted to x in [xl, xr))
 *   with "min (or max) over all lines at x" queries.
 *   LiChaoTree takes the query x-coordinates up front (offline); queries must use them.
 *   DynamicLiChaoTree works on all integers x in [lo, hi) and creates nodes on demand.
 *   Max = true turns min into max (lines are stored negated).
 * Usage:
 *   LiChaoTree<long long> lc(xs);           // xs: every x that will be queried
 *   lc.add_line(a, b);
 *   lc.add_segment(a, b, xl, xr);           // line only on xl <= x < xr
 *   lc.query(x);                            // x in xs; INF if no line covers x
 *   DynamicLiChaoTree<long long, true> dl(-1e9, 1e9 + 1);   // max version
 *   dl.add_line(a, b);  dl.add_segment(a, b, xl, xr);  dl.query(x);   // -INF if none
 * Complexity: add_line and query O(log n), add_segment O(log^2 n), with n = |xs| or hi - lo.
 *   Dynamic memory: at most 1 new node per add_line, O(log n) per add_segment.
 * Notes: a*x + b must not overflow T for any stored line and queried x (|a|, |x| <= 1e9 and
 *   |b| <= 1e18 is fine in long long). For floating T, INF is still numeric_limits::max().
 *   Many segments over a wide range are slow in the dynamic tree (4e5 segments on a 2e9
 *   range: ~30 nodes each, ~4 s); use LiChaoTree when the query points are known up front.
 */
#pragma once
#include <cassert>

template <class T>
struct LiChaoLine {
    T a, b;
    T operator()(T x) const { return a * x + b; }
};

// The placeholder line {0, INF} never wins, so there is no need to push it down.
template <class T>
bool li_chao_is_empty(const LiChaoLine<T>& l) {
    return l.a == 0 && l.b == numeric_limits<T>::max();
}

template <class T, bool Max = false>
struct LiChaoTree {
    using Line = LiChaoLine<T>;
    static constexpr T INF = numeric_limits<T>::max();
    int n;
    vector<T> xs;
    vector<Line> tree;  // tree[k]: the line kept at node k (its winner at the midpoint)

    LiChaoTree(vector<T> xs_) : xs(std::move(xs_)) {
        sort(xs.begin(), xs.end());
        xs.erase(unique(xs.begin(), xs.end()), xs.end());
        n = (int)xs.size();
        tree.assign(4 * max(n, 1), Line{0, INF});
    }

    void add_line(T a, T b) {
        if (Max) a = -a, b = -b;
        if (n) insert(1, 0, n, Line{a, b});
    }

    // The line on xl <= x < xr only.
    void add_segment(T a, T b, T xl, T xr) {
        if (Max) a = -a, b = -b;
        int l = index(xl), r = index(xr);
        if (l < r) add_rec(1, 0, n, l, r, Line{a, b});
    }

    T query(T x) const {
        int i = index(x);
        assert(i < n && xs[i] == x);
        T res = INF;
        int k = 1, l = 0, r = n;
        while (true) {
            res = min(res, tree[k](x));
            if (r - l == 1) break;
            int m = (l + r) / 2;
            if (i < m) k = 2 * k, r = m;
            else k = 2 * k + 1, l = m;
        }
        return Max ? -res : res;
    }

private:
    int index(T x) const { return int(lower_bound(xs.begin(), xs.end(), x) - xs.begin()); }

    // Node k covers xs[l..r); the segment covers xs[ql..qr).
    void add_rec(int k, int l, int r, int ql, int qr, Line line) {
        if (qr <= l || r <= ql) return;
        if (ql <= l && r <= qr) return insert(k, l, r, line);
        int m = (l + r) / 2;
        add_rec(2 * k, l, m, ql, qr, line);
        add_rec(2 * k + 1, m, r, ql, qr, line);
    }

    // Keep the better line at the midpoint here; the other one can only win on one side.
    void insert(int k, int l, int r, Line line) {
        while (true) {
            int m = (l + r) / 2;
            bool left_better = line(xs[l]) < tree[k](xs[l]);
            bool mid_better = line(xs[m]) < tree[k](xs[m]);
            if (mid_better) swap(tree[k], line);
            if (r - l == 1 || li_chao_is_empty(line)) return;
            if (left_better != mid_better) k = 2 * k, r = m;  // they cross in [l, m)
            else k = 2 * k + 1, l = m;
        }
    }
};

template <class T, bool Max = false>
struct DynamicLiChaoTree {
    using Line = LiChaoLine<T>;
    static constexpr T INF = numeric_limits<T>::max();
    long long lo, hi;
    vector<Line> line;
    vector<array<int, 2>> ch;  // children, -1 = absent

    DynamicLiChaoTree(long long lo_, long long hi_) : lo(lo_), hi(hi_) {
        assert(lo < hi);
        new_node();
    }

    void add_line(T a, T b) { add_segment(a, b, lo, hi); }

    // The line on xl <= x < xr only.
    void add_segment(T a, T b, long long xl, long long xr) {
        if (Max) a = -a, b = -b;
        xl = max(xl, lo), xr = min(xr, hi);
        if (xl < xr) add_rec(0, lo, hi, xl, xr, Line{a, b});
    }

    T query(long long x) const {
        assert(lo <= x && x < hi);
        T res = INF;
        int k = 0;
        long long l = lo, r = hi;
        while (k != -1) {
            res = min(res, line[k](T(x)));
            long long m = l + (r - l) / 2;
            if (x < m) k = ch[k][0], r = m;
            else k = ch[k][1], l = m;
        }
        return Max ? -res : res;
    }

private:
    int new_node() {
        line.push_back(Line{0, INF}), ch.push_back({-1, -1});
        return (int)line.size() - 1;
    }

    int child(int k, int side) {
        if (ch[k][side] == -1) {
            int c = new_node();
            ch[k][side] = c;
        }
        return ch[k][side];
    }

    void add_rec(int k, long long l, long long r, long long ql, long long qr, Line ln) {
        if (ql <= l && r <= qr) return insert(k, l, r, ln);
        long long m = l + (r - l) / 2;
        if (ql < m) add_rec(child(k, 0), l, m, ql, qr, ln);
        if (m < qr) add_rec(child(k, 1), m, r, ql, qr, ln);
    }

    void insert(int k, long long l, long long r, Line ln) {
        while (true) {
            long long m = l + (r - l) / 2;
            bool left_better = ln(T(l)) < line[k](T(l));
            bool mid_better = ln(T(m)) < line[k](T(m));
            if (mid_better) swap(line[k], ln);
            if (r - l == 1 || li_chao_is_empty(ln)) return;
            if (left_better != mid_better) k = child(k, 0), r = m;
            else k = child(k, 1), l = m;
        }
    }
};
