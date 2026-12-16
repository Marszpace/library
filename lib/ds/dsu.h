/**
 * Title: Disjoint Set Union (Union-Find)
 * Description: Union by size + path compression.
 * Usage:
 *   DSU d(n);
 *   d.unite(a, b);          // true if a and b were in different sets
 *   d.same(a, b);  d.find(a);  d.size(a);  d.count();   // count = number of sets
 *   vector<vector<int>> g = d.groups();                 // members of every set
 * Complexity: amortized O(alpha(n)) per operation; groups() O(n).
 */
#pragma once

struct DSU {
    vector<int> p;  // p[x] < 0: x is a root and -p[x] is its set size; else parent of x
    int sets;

    DSU(int n = 0) : p(n, -1), sets(n) {}

    int find(int x) { return p[x] < 0 ? x : p[x] = find(p[x]); }
    bool same(int a, int b) { return find(a) == find(b); }
    int size(int x) { return -p[find(x)]; }
    int count() const { return sets; }

    bool unite(int a, int b) {
        a = find(a), b = find(b);
        if (a == b) return false;
        if (p[a] > p[b]) swap(a, b);  // a is the larger set
        p[a] += p[b];
        p[b] = a;
        sets--;
        return true;
    }

    vector<vector<int>> groups() {
        int n = (int)p.size();
        vector<vector<int>> by_root(n), res;
        for (int x = 0; x < n; x++) by_root[find(x)].push_back(x);
        for (auto& g : by_root) {
            if (!g.empty()) res.push_back(std::move(g));
        }
        return res;
    }
};
