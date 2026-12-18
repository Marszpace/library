/**
 * Title: Flow with Lower Bounds
 * Description: Flows where every edge u -> v carries between lo and hi units. Reduction:
 *   pre-send lo on each edge, which leaves demands at the endpoints; a super source and
 *   super sink must then saturate those demands in the graph of capacities hi - lo. For an
 *   s-t flow, a t -> s edge turns it into a circulation; that feasible flow is then
 *   increased (max) or decreased (min) with ordinary augmenting paths.
 * Usage:
 *   LowerBoundFlow<long long> lb(n);
 *   int e = lb.add_edge(u, v, lo, hi);           // 0 <= lo <= hi
 *   bool ok = lb.circulation();                   // feasible circulation?
 *   optional<long long> f = lb.max_flow(s, t);    // nullopt if no feasible flow
 *   optional<long long> g = lb.min_flow(s, t);    // value = net flow out of s (can be < 0)
 *   lb.flow(e);                                   // flow on e after a successful call
 * Complexity: one or two Dinic runs on n + 2 vertices and m + n + 1 edges.
 * Notes: Min-cost flow with lower bounds: min_cost_b_flow in flow/min-cost-flow.h.
 */
#pragma once
#include "flow/dinic.h"
#include <cassert>

template <class Cap>
struct LowerBoundFlow {
    struct BoundedEdge {
        int u, v;
        Cap lo, hi;
    };
    int n;
    vector<BoundedEdge> edges;
    vector<Cap> result;

    LowerBoundFlow(int n_) : n(n_) {}

    int add_edge(int u, int v, Cap lo, Cap hi) {
        assert(0 <= u && u < n && 0 <= v && v < n && 0 <= lo && lo <= hi);
        edges.push_back({u, v, lo, hi});
        return (int)edges.size() - 1;
    }
    Cap flow(int id) const { return result[id]; }

    bool circulation() { return solve(-1, -1, 0).has_value(); }
    optional<Cap> max_flow(int s, int t) { return solve(s, t, 1); }
    optional<Cap> min_flow(int s, int t) { return solve(s, t, -1); }

private:
    // dir 0: circulation; 1: maximize, -1: minimize the net flow out of s
    optional<Cap> solve(int s, int t, int dir) {
        assert(dir == 0 || (s != t && 0 <= s && s < n && 0 <= t && t < n));
        int src = n, snk = n + 1;
        Dinic<Cap> mf(n + 2);
        vector<Cap> demand(n, Cap(0));  // inflow minus outflow forced by the lower bounds
        vector<int> ids;
        Cap big = 1;  // exceeds any |flow value|
        for (auto& e : edges) {
            ids.push_back(mf.add_edge(e.u, e.v, e.hi - e.lo));
            demand[e.v] += e.lo, demand[e.u] -= e.lo, big += e.hi;
        }
        int back = dir ? mf.add_edge(t, s, big, big) : -1;  // either direction
        Cap need = 0;
        for (int v = 0; v < n; v++) {
            if (demand[v] > 0) mf.add_edge(src, v, demand[v]), need += demand[v];
            else if (demand[v] < 0) mf.add_edge(v, snk, -demand[v]);
        }
        if (mf.max_flow(src, snk) != need) return nullopt;
        Cap value = 0;
        if (dir) {
            value = mf.flow(back);  // feasible s-t flow carried back along t -> s
            auto [u, i] = mf.pos[back];  // delete the back edge, keeping the rest of the flow
            auto& arc = mf.g[u][i];
            arc.cap = mf.g[arc.to][arc.rev].cap = 0;
            // src and snk are dead ends now: their arcs are saturated
            if (dir == 1) value += mf.max_flow(s, t);
            else value -= mf.max_flow(t, s);
        }
        result.assign(edges.size(), Cap(0));
        for (size_t i = 0; i < edges.size(); i++) result[i] = edges[i].lo + mf.flow(ids[i]);
        return value;
    }
};
