/**
 * Title: Min-Cost Flow (successive shortest paths) and Min-Cost b-Flow
 * Description: MinCostFlow sends flow from s to t along cheapest augmenting paths
 *   (Dijkstra with potentials). Negative edge costs are allowed if there is no negative
 *   cycle (initial potentials by Bellman-Ford). min_cost_b_flow solves the general problem
 *   with supplies b[v], lower and upper bounds and any costs (negative cycles and
 *   self-loops included) by capacity scaling, returning the flow and optimal duals.
 * Usage:
 *   MinCostFlow<long long, long long> mcf(n);
 *   int e = mcf.add_edge(u, v, cap, cost);
 *   auto [flow, cost] = mcf.flow(s, t);          // or mcf.flow(s, t, limit)
 *   mcf.edge_flow(e);
 *   vector<BFlowEdge<long long, long long>> es = {{from, to, lower, upper, cost}, ...};
 *   auto res = min_cost_b_flow<long long, long long>(n, b, es);  // b[v] > 0 supply
 *   if (res.feasible) res.cost, res.flow[e], res.potential[v];
 * Complexity: flow: O(F m log n) for total flow F (pseudo-polynomial, fast in practice),
 *   plus O(nm) when there are negative costs. min_cost_b_flow: O(m^2 log n log U) for
 *   U = max capacity / supply (polynomial), plus O(nm) for the duals.
 * Notes: MinCostFlow needs a residual graph without negative cycles, also when edges are
 *   added between flow calls. Cost must hold flow * path cost and the total cost: use
 *   __int128 for big instances (no numeric_limits is needed for Cost). Duals satisfy
 *   cost[e] + p[from] - p[to] >= 0 if flow < upper and <= 0 if flow > lower.
 */
#pragma once
#include <cassert>

template <class Cap, class Cost>
struct MinCostFlow {
    struct Edge {
        int to, rev;
        Cap cap;
        Cost cost;
    };
    int n;
    vector<vector<Edge>> g;
    vector<pair<int, int>> pos;
    vector<Cap> orig;
    vector<Cost> pot;  // potentials: reduced costs cost + pot[u] - pot[v] >= 0 on usable edges
    bool negative = false;

    MinCostFlow(int n_) : n(n_), g(n_), pot(n_, Cost(0)) {}

    int add_edge(int u, int v, Cap cap, Cost cost) {
        assert(0 <= u && u < n && 0 <= v && v < n && u != v && cap >= 0);
        int id = (int)pos.size();
        pos.push_back({u, (int)g[u].size()});
        orig.push_back(cap);
        int ru = (int)g[u].size(), rv = (int)g[v].size();
        g[u].push_back({v, rv, cap, cost});
        g[v].push_back({u, ru, Cap(0), -cost});
        if (cost + pot[u] - pot[v] < Cost(0)) negative = true;  // potentials must be redone
        return id;
    }

    Cap edge_flow(int id) const {
        auto [u, i] = pos[id];
        return orig[id] - g[u][i].cap;
    }

    pair<Cap, Cost> flow(int s, int t, Cap limit = numeric_limits<Cap>::max()) {
        if (negative) init_potentials(s), negative = false;
        Cap total = 0;
        Cost cost = Cost(0);
        vector<Cost> dist(n);
        vector<char> reached(n);
        vector<int> pv(n), pe(n);  // previous vertex / edge index on the shortest path
        while (total < limit) {
            // Dijkstra on reduced costs; `reached` replaces an infinite distance.
            fill(reached.begin(), reached.end(), false);
            using Item = pair<Cost, int>;
            priority_queue<Item, vector<Item>, greater<Item>> pq;
            dist[s] = Cost(0), reached[s] = true;
            pq.push({Cost(0), s});
            vector<char> done(n, false);
            while (!pq.empty()) {
                auto [d, u] = pq.top();
                pq.pop();
                if (done[u]) continue;
                done[u] = true;
                for (int i = 0; i < (int)g[u].size(); i++) {
                    Edge& e = g[u][i];
                    if (e.cap <= 0) continue;
                    Cost nd = d + e.cost + pot[u] - pot[e.to];
                    if (!reached[e.to] || nd < dist[e.to]) {
                        dist[e.to] = nd, reached[e.to] = true, pv[e.to] = u, pe[e.to] = i;
                        pq.push({nd, e.to});
                    }
                }
            }
            if (!done[t]) break;
            for (int v = 0; v < n; v++) {
                if (done[v]) pot[v] += dist[v];
            }
            Cap f = limit - total;
            for (int v = t; v != s; v = pv[v]) f = min(f, g[pv[v]][pe[v]].cap);
            for (int v = t; v != s; v = pv[v]) {
                Edge& e = g[pv[v]][pe[v]];
                e.cap -= f, g[v][e.rev].cap += f;
            }
            total += f;
            cost += Cost(f) * (pot[t] - pot[s]);
        }
        return {total, cost};
    }

private:
    // Bellman-Ford from s over usable edges (no negative cycles assumed).
    void init_potentials(int s) {
        vector<char> reached(n, false);
        reached[s] = true;
        pot.assign(n, Cost(0));
        for (int round = 0; round < n; round++) {
            bool changed = false;
            for (int u = 0; u < n; u++) {
                if (!reached[u]) continue;
                for (auto& e : g[u]) {
                    if (e.cap > 0 && (!reached[e.to] || pot[u] + e.cost < pot[e.to])) {
                        pot[e.to] = pot[u] + e.cost, reached[e.to] = true, changed = true;
                    }
                }
            }
            if (!changed) break;
        }
    }
};

template <class Cap, class Cost>
struct BFlowEdge {
    int from, to;
    Cap lower, upper;
    Cost cost;
};

template <class Cap, class Cost>
struct BFlowResult {
    bool feasible = false;
    Cost cost = Cost(0);
    vector<Cap> flow;
    vector<Cost> potential;
};

template <class Cap, class Cost>
BFlowResult<Cap, Cost> min_cost_b_flow(int n, vector<Cap> b, const vector<BFlowEdge<Cap, Cost>>& es) {
    // Capacity scaling on the residual graph of "every edge at its lower bound".
    struct Arc {
        int to, rev;
        Cap cap;
        Cost cost;
    };
    int m = (int)es.size();
    vector<vector<Arc>> g(n);
    vector<pair<int, int>> pos(m);
    Cap maxv = 1, total = 0;
    for (int i = 0; i < m; i++) {
        auto& e = es[i];
        assert(e.lower <= e.upper);
        b[e.from] -= e.lower, b[e.to] += e.lower;
        int ru = (int)g[e.from].size(), rv = (int)g[e.to].size() + (e.from == e.to);
        pos[i] = {e.from, ru};
        g[e.from].push_back({e.to, rv, e.upper - e.lower, e.cost});
        g[e.to].push_back({e.from, ru, Cap(0), -e.cost});
        maxv = max(maxv, e.upper - e.lower);
    }
    for (int v = 0; v < n; v++) total += b[v], maxv = max(maxv, b[v] < 0 ? -b[v] : b[v]);
    BFlowResult<Cap, Cost> res;
    if (total != 0) return res;

    vector<Cost> p(n, Cost(0)), dist(n);  // p: potentials; b: remaining supply (excess)
    auto reduced = [&](int u, const Arc& a) { return a.cost + p[u] - p[a.to]; };
    auto push = [&](int u, Arc& a, Cap f) {
        a.cap -= f, g[a.to][a.rev].cap += f;
        b[u] -= f, b[a.to] += f;
    };
    Cap delta = 1;
    while (delta <= maxv / 2) delta *= 2;
    for (; delta >= 1; delta /= 2) {
        // Make every arc with capacity >= delta have non-negative reduced cost.
        for (int u = 0; u < n; u++) {
            for (auto& a : g[u]) {
                if (a.cap >= delta && reduced(u, a) < Cost(0)) push(u, a, a.cap);
            }
        }
        // Augment delta units along shortest paths from excess >= delta to deficit >= delta.
        while (true) {
            vector<char> reached(n, false), done(n, false);
            vector<pair<int, int>> prev(n, {-1, -1});
            using Item = pair<Cost, int>;
            priority_queue<Item, vector<Item>, greater<Item>> pq;
            for (int v = 0; v < n; v++) {
                if (b[v] >= delta) dist[v] = Cost(0), reached[v] = true, pq.push({Cost(0), v});
            }
            if (pq.empty()) break;
            int t = -1;
            Cost far = Cost(0);
            while (!pq.empty()) {
                auto [d, u] = pq.top();
                pq.pop();
                if (done[u]) continue;
                done[u] = true, far = d;
                if (t == -1 && b[u] <= -delta) t = u;
                for (int i = 0; i < (int)g[u].size(); i++) {
                    Arc& a = g[u][i];
                    if (a.cap < delta) continue;
                    Cost nd = d + reduced(u, a);
                    if (!reached[a.to] || nd < dist[a.to]) {
                        dist[a.to] = nd, reached[a.to] = true, prev[a.to] = {u, i};
                        pq.push({nd, a.to});
                    }
                }
            }
            if (t == -1) break;
            // Unreached vertices move by the largest distance, keeping reduced costs >= 0.
            for (int v = 0; v < n; v++) p[v] += done[v] ? dist[v] : far;
            for (int v = t; prev[v].first != -1; v = prev[v].first) {
                auto [u, i] = prev[v];
                push(u, g[u][i], delta);
            }
        }
    }
    for (int v = 0; v < n; v++) {
        if (b[v] != 0) return res;
    }
    res.feasible = true;
    res.flow.resize(m);
    for (int i = 0; i < m; i++) {
        auto [u, j] = pos[i];
        res.flow[i] = es[i].upper - g[u][j].cap;
        res.cost += Cost(res.flow[i]) * es[i].cost;
    }
    // Duals: shortest distances in the final residual graph from a virtual source joined to
    // every vertex (no negative cycles at optimality); this keeps them small.
    res.potential.assign(n, Cost(0));
    for (int round = 0; round < n; round++) {
        bool changed = false;
        for (int u = 0; u < n; u++) {
            for (auto& a : g[u]) {
                if (a.cap > 0 && res.potential[u] + a.cost < res.potential[a.to]) {
                    res.potential[a.to] = res.potential[u] + a.cost, changed = true;
                }
            }
        }
        if (!changed) break;
    }
    return res;
}
