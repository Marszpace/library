/**
 * Title: K Shortest Walks (Eppstein)
 * Description: The lengths of the k shortest walks from s to t (vertices and edges may
 *   repeat; equal lengths count separately). Every walk = the shortest-path tree towards t
 *   plus a sequence of "sidetrack" edges, each costing c + dist[w] - dist[v] extra.
 *   Persistent heaps share, for each vertex, the sidetracks available on its tree path to t;
 *   a best-first search over them lists the walks in order.
 * Usage:
 *   vector<long long> d = k_shortest_walks<long long>(n, edges, s, t, k);
 *   // edges: vector<tuple<int, int, T>> (u, v, w >= 0); d.size() < k if fewer walks exist
 * Complexity: O(m log m + k log k) time, O(m log m) memory.
 */
#pragma once
#include "ds/meldable-heap.h"

template <class T>
vector<T> k_shortest_walks(int n, const vector<tuple<int, int, T>>& edges, int s, int t, int k) {
    int m = (int)edges.size();
    // Dijkstra towards t on reversed edges; next_edge[v] = tree edge leaving v.
    vector<vector<int>> radj(n);
    for (int i = 0; i < m; i++) radj[get<1>(edges[i])].push_back(i);
    vector<T> dist(n);
    vector<char> done(n, false), reached(n, false);
    vector<int> next_edge(n, -1), order;
    using Item = pair<T, int>;
    priority_queue<Item, vector<Item>, greater<Item>> pq;
    dist[t] = T(0), reached[t] = true, pq.push({T(0), t});
    while (!pq.empty()) {
        auto [d, v] = pq.top();
        pq.pop();
        if (done[v]) continue;
        done[v] = true, order.push_back(v);
        for (int i : radj[v]) {
            int u = get<0>(edges[i]);
            T nd = d + get<2>(edges[i]);
            if (reached[u] && nd >= dist[u]) continue;
            dist[u] = nd, reached[u] = true, next_edge[u] = i;
            pq.push({nd, u});
        }
    }
    if (!done[s]) return {};
    // heap[v]: sidetracks (extra cost, edge) from v and from every vertex on v's tree path.
    MeldableHeap<pair<T, int>, less<pair<T, int>>, true> h;
    vector<int> heap(n, 0);
    vector<vector<int>> out(n);
    for (int i = 0; i < m; i++) out[get<0>(edges[i])].push_back(i);
    for (int v : order) {  // increasing distance: the tree parent is done first
        int root = next_edge[v] == -1 ? 0 : heap[get<1>(edges[next_edge[v]])];
        for (int i : out[v]) {
            int to = get<1>(edges[i]);
            if (i == next_edge[v] || !done[to]) continue;
            root = h.push(root, {get<2>(edges[i]) + dist[to] - dist[v], i});
        }
        heap[v] = root;
    }
    // Best-first search: a state is a heap node; its walk takes that node's sidetrack last.
    vector<T> res = {dist[s]};
    priority_queue<pair<T, int>, vector<pair<T, int>>, greater<pair<T, int>>> q;
    if (heap[s]) q.push({dist[s] + h.top(heap[s]).first, heap[s]});
    while ((int)res.size() < k && !q.empty()) {
        auto [c, x] = q.top();
        q.pop();
        res.push_back(c);
        T own = h.t[x].val.first;
        for (int y : {h.t[x].l, h.t[x].r})  // replace the last sidetrack by a worse one
            if (y) q.push({c - own + h.t[y].val.first, y});
        int after = heap[get<1>(edges[h.t[x].val.second])];  // append another sidetrack
        if (after) q.push({c + h.t[after].val.first, after});
    }
    if ((int)res.size() > k) res.resize(k);
    return res;
}
