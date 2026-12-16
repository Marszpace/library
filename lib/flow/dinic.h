/**
 * Title: Dinic's Max Flow
 * Description: Maximum flow by blocking flows on BFS level graphs, with min cut recovery.
 *   max_flow can be called again after adding edges (it continues from the current flow).
 * Usage:
 *   Dinic<long long> mf(n);
 *   int e = mf.add_edge(u, v, cap);              // optional 4th arg: reverse capacity
 *   long long f = mf.max_flow(s, t);
 *   mf.flow(e);                                  // flow on edge e (negative = backwards)
 *   vector<char> side = mf.min_cut();            // side[v]: v reachable from s in the residual
 * Complexity: O(n^2 m) in general; O(m sqrt(n)) for unit-capacity bipartite matching.
 * Notes: Recursive DFS (depth up to n).
 */
#pragma once
#include <cassert>

template <class Cap>
struct Dinic {
    struct Edge {
        int to, rev;
        Cap cap;  // residual capacity
    };
    int n;
    vector<vector<Edge>> g;
    vector<pair<int, int>> pos;  // edge id -> (vertex, index in g[vertex])
    vector<Cap> orig;            // original forward capacity
    vector<int> level, it;

    Dinic(int n_) : n(n_), g(n_) {}

    int add_edge(int u, int v, Cap cap, Cap rev_cap = 0) {
        assert(0 <= u && u < n && 0 <= v && v < n && cap >= 0 && rev_cap >= 0);
        int id = (int)pos.size();
        pos.push_back({u, (int)g[u].size()});
        orig.push_back(cap);
        int ru = (int)g[u].size(), rv = (int)g[v].size() + (u == v);
        g[u].push_back({v, rv, cap});
        g[v].push_back({u, ru, rev_cap});
        return id;
    }

    Cap flow(int id) const {
        auto [u, i] = pos[id];
        return orig[id] - g[u][i].cap;
    }

    Cap max_flow(int s, int t) {
        Cap total = 0;
        while (bfs(s, t)) {
            it.assign(n, 0);
            while (Cap f = dfs(t, s, numeric_limits<Cap>::max())) total += f;
        }
        return total;
    }

    vector<char> min_cut() const {
        vector<char> side(n, false);
        for (int v = 0; v < n; v++) side[v] = level[v] >= 0;  // the last BFS failed to reach t
        return side;
    }

private:
    bool bfs(int s, int t) {
        level.assign(n, -1);
        level[s] = 0;
        queue<int> q;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            if (level[t] >= 0 && level[u] >= level[t]) break;  // deeper vertices cannot help
            for (auto& e : g[u]) {
                if (e.cap > 0 && level[e.to] < 0) level[e.to] = level[u] + 1, q.push(e.to);
            }
        }
        return level[t] >= 0;
    }
    // Pull up to f units from s into v, walking backwards along level-decreasing arcs.
    // Every labelled vertex has a level path from s, so (unlike a DFS from s) this never
    // explores dead ends; it[v] skips arcs already used up in this phase.
    Cap dfs(int v, int s, Cap f) {
        if (v == s) return f;
        Cap pushed = 0;
        for (int& i = it[v]; i < (int)g[v].size(); i++) {
            Edge& e = g[v][i];
            Edge& arc = g[e.to][e.rev];  // the arc e.to -> v
            if (arc.cap <= 0 || level[e.to] < 0 || level[e.to] >= level[v]) continue;
            Cap d = dfs(e.to, s, min(f - pushed, arc.cap));
            if (d <= 0) continue;
            arc.cap -= d, e.cap += d;
            pushed += d;
            if (pushed == f) return pushed;  // keep it[v]: this arc may have capacity left
        }
        return pushed;
    }
};
