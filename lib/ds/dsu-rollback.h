/**
 * Title: DSU with Rollback
 * Description: Union by size without path compression, so every union can be undone.
 *   Used for offline dynamic connectivity, divide and conquer over queries, and
 *   DFS over a version tree ("persistent" union-find offline).
 * Usage:
 *   RollbackDSU d(n);
 *   int t = d.time();       // snapshot
 *   d.unite(a, b);          // true if merged
 *   d.same(a, b);  d.size(a);  d.count();
 *   d.rollback(t);          // undo every unite made after the snapshot
 * Complexity: find / unite / same O(log n); rollback O(1) per undone unite.
 */
#pragma once
#include <cassert>

struct RollbackDSU {
    vector<int> p;               // p[x] < 0: root with size -p[x]
    vector<pair<int, int>> ops;  // (absorbed root b, previous p[b]) for each successful unite
    int sets;

    RollbackDSU(int n = 0) : p(n, -1), sets(n) {}

    int find(int x) const {
        while (p[x] >= 0) x = p[x];
        return x;
    }
    bool same(int a, int b) const { return find(a) == find(b); }
    int size(int x) const { return -p[find(x)]; }
    int count() const { return sets; }
    int time() const { return (int)ops.size(); }

    bool unite(int a, int b) {
        a = find(a), b = find(b);
        if (a == b) return false;
        if (p[a] > p[b]) swap(a, b);
        ops.push_back({b, p[b]});
        p[a] += p[b];
        p[b] = a;
        sets--;
        return true;
    }

    void rollback(int t) {
        assert(0 <= t && t <= time());
        while (time() > t) {
            auto [b, old] = ops.back();
            ops.pop_back();
            int a = p[b];
            p[a] -= old;
            p[b] = old;
            sets++;
        }
    }
};
