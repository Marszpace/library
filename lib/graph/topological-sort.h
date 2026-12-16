/**
 * Title: Topological Sort and Directed Cycle
 * Description: topological_sort (Kahn) orders a DAG so every edge goes forward; on a graph
 *   with a cycle the result is shorter than n. find_directed_cycle returns one cycle as
 *   vertices and edge ids (works with self-loops and multi-edges).
 * Usage:
 *   vector<vector<int>> g(n);                    // g[u] = out-neighbours
 *   vector<int> order = topological_sort(g);     // order.size() < n  <=>  cycle
 *   vector<pair<int, int>> edges;                // directed (u, v), id = index
 *   auto [vs, es] = find_directed_cycle(n, edges);   // es[i] goes vs[i] -> vs[(i+1) % k]
 *   // both empty if the graph is acyclic
 * Complexity: O(n + m).
 * Notes: Kahn with a min-heap instead of the queue gives the lexicographically smallest order.
 */
#pragma once

vector<int> topological_sort(const vector<vector<int>>& g) {
    int n = (int)g.size();
    vector<int> indeg(n, 0), order;
    for (auto& adj : g) {
        for (int v : adj) indeg[v]++;
    }
    for (int v = 0; v < n; v++) {
        if (indeg[v] == 0) order.push_back(v);
    }
    for (int i = 0; i < (int)order.size(); i++) {  // order doubles as the queue
        for (int v : g[order[i]]) {
            if (--indeg[v] == 0) order.push_back(v);
        }
    }
    return order;
}

pair<vector<int>, vector<int>> find_directed_cycle(int n, const vector<pair<int, int>>& edges) {
    vector<vector<int>> out(n);  // edge ids
    for (int i = 0; i < (int)edges.size(); i++) out[edges[i].first].push_back(i);
    // Iterative DFS. state: 0 = new, 1 = on the stack, 2 = finished.
    vector<int> state(n, 0), par_edge(n, -1), it(n, 0);
    for (int root = 0; root < n; root++) {
        if (state[root]) continue;
        vector<int> stk = {root};
        state[root] = 1;
        while (!stk.empty()) {
            int u = stk.back();
            if (it[u] == (int)out[u].size()) {
                state[u] = 2, stk.pop_back();
                continue;
            }
            int e = out[u][it[u]++], v = edges[e].second;
            if (state[v] == 0) {
                state[v] = 1, par_edge[v] = e, stk.push_back(v);
            } else if (state[v] == 1) {  // back edge u -> v closes a cycle v ... u
                vector<int> vs, es = {e};
                for (int x = u; x != v; x = edges[par_edge[x]].first) es.push_back(par_edge[x]);
                reverse(es.begin(), es.end());
                for (int id : es) vs.push_back(edges[id].first);
                return {vs, es};
            }
        }
    }
    return {};
}
