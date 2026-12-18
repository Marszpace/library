/**
 * Title: Push-Relabel Max Flow (highest label, gap heuristic)
 * Description: Maximum flow with the same interface as Dinic. Phase 1 pushes excess
 *   towards t from the highest active vertex; vertices that can no longer reach t (found
 *   by the gap heuristic) stop at height n. Phase 2 runs the same loop towards s to return
 *   their excess, so edge flows form a valid flow afterwards.
 * Usage:
 *   PushRelabel<long long> mf(n);
 *   int e = mf.add_edge(u, v, cap);              // optional 4th arg: reverse capacity
 *   long long f = mf.max_flow(s, t);             // again later: adds more flow
 *   mf.flow(e);                                  // flow on edge e (negative = backwards)
 *   vector<char> side = mf.min_cut();            // v reachable from s in the residual
 * Complexity: O(n^2 sqrt(m)). Gap and global relabeling heuristics; competitive with Dinic,
 *   and more robust on dense or adversarial graphs.
 * Notes: Iterative. The total capacity out of s must fit in Cap.
 */
#pragma once
#include <cassert>

template <class Cap>
struct PushRelabel {
    struct Edge {
        int to, rev;
        Cap cap;  // residual capacity
    };
    int n;
    vector<vector<Edge>> g;
    vector<pair<int, int>> pos;  // edge id -> (vertex, index in g[vertex])
    vector<Cap> orig, excess;
    vector<int> height, cur;
    vector<int> head, nxt, prv;  // all vertices at each height < n, as doubly linked lists
    vector<vector<int>> active;  // active[h]: vertices with excess at height h (may be stale)
    int max_h = 0, hi = 0, last_s = -1;
    long long work = 0;

    PushRelabel(int n_) : n(n_), g(n_) {}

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
        assert(s != t);
        last_s = s;
        excess.assign(n, Cap(0));
        for (auto& e : g[s])
            if (e.to != s && e.cap > 0) push(s, e, e.cap);
        discharge_all(t, s);
        Cap value = excess[t];
        discharge_all(s, t);  // return stranded excess to s
        return value;
    }

    vector<char> min_cut() const {
        vector<char> side(n, false);
        if (last_s < 0) return side;
        vector<int> stk = {last_s};
        side[last_s] = true;
        while (!stk.empty()) {
            int u = stk.back();
            stk.pop_back();
            for (auto& e : g[u])
                if (e.cap > 0 && !side[e.to]) side[e.to] = true, stk.push_back(e.to);
        }
        return side;
    }

private:
    void push(int u, Edge& e, Cap d) {
        e.cap -= d, g[e.to][e.rev].cap += d;
        excess[u] -= d, excess[e.to] += d;
    }

    void list_add(int v) {
        int h = height[v];
        prv[v] = -1, nxt[v] = head[h];
        if (head[h] != -1) prv[head[h]] = v;
        head[h] = v, max_h = max(max_h, h);
    }
    void list_remove(int v) {
        if (prv[v] != -1) nxt[prv[v]] = nxt[v];
        else head[height[v]] = nxt[v];
        if (nxt[v] != -1) prv[nxt[v]] = prv[v];
    }

    // Exact heights = residual distances to sink (n if unreachable); rebuilds all buckets.
    void global_relabel(int sink, int blocked) {
        height.assign(n, n), head.assign(n, -1), active.assign(n, {});
        height[sink] = 0;
        vector<int> q = {sink};
        for (size_t i = 0; i < q.size(); i++) {
            int v = q[i];
            for (auto& e : g[v])
                if (e.to != blocked && height[e.to] == n && g[e.to][e.rev].cap > 0)
                    height[e.to] = height[v] + 1, q.push_back(e.to);
        }
        max_h = hi = 0, work = 0;
        for (int v : q) {
            cur[v] = 0;
            list_add(v);
            if (v != sink && excess[v] > 0) active[height[v]].push_back(v), hi = max(hi, height[v]);
        }
    }

    // Move all excess (except at sink and blocked) towards sink. Heights >= n are inactive.
    void discharge_all(int sink, int blocked) {
        nxt.assign(n, -1), prv.assign(n, -1), cur.assign(n, 0);
        long long arcs = 0;
        for (auto& adj : g) arcs += (long long)adj.size();
        global_relabel(sink, blocked);
        while (hi >= 0) {
            if (active[hi].empty()) {
                hi--;
                continue;
            }
            int v = active[hi].back();
            active[hi].pop_back();
            if (height[v] != hi || excess[v] <= 0) continue;  // stale entry
            while (excess[v] > 0 && height[v] < n) {
                if (cur[v] == (int)g[v].size()) {
                    relabel(v);
                    continue;
                }
                Edge& e = g[v][cur[v]];
                if (e.cap > 0 && height[v] == height[e.to] + 1) {
                    bool was_idle = excess[e.to] <= 0;
                    push(v, e, min(excess[v], e.cap));
                    if (was_idle && e.to != sink && e.to != blocked) {
                        active[height[e.to]].push_back(e.to);
                        hi = max(hi, height[e.to]);  // v may have been relabeled above hi
                    }
                } else {
                    cur[v]++;
                }
            }
            if (work > 4 * n + arcs) global_relabel(sink, blocked);
        }
    }

    void relabel(int v) {
        int old = height[v];
        list_remove(v);
        work += (long long)g[v].size() + 6;
        cur[v] = 0;
        if (head[old] == -1) {
            // gap: v was the last vertex at height old, so nothing above it reaches the sink
            for (int h = old + 1; h <= max_h; h++) {
                for (int u = head[h]; u != -1; u = nxt[u]) height[u] = n;
                head[h] = -1;
            }
            max_h = old - 1, height[v] = n;
            return;
        }
        int h = n;
        for (auto& e : g[v])
            if (e.cap > 0) h = min(h, height[e.to] + 1);
        height[v] = min(h, n);
        if (height[v] < n) list_add(v);
    }
};
