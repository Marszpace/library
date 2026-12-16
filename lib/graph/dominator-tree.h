/**
 * Title: Dominator Tree (Lengauer-Tarjan)
 * Description: u dominates v if every path from root to v passes through u. The immediate
 *   dominator idom[v] is the closest strict dominator; these form a tree rooted at root.
 * Usage:
 *   vector<int> idom = dominator_tree(g, root);   // g: directed adjacency lists
 *   idom[root] == root;  idom[v] == -1 if v is unreachable from root
 * Complexity: O(m log n).
 */
#pragma once

inline vector<int> dominator_tree(const vector<vector<int>>& g, int root) {
    int n = (int)g.size();
    vector<int> num(n, -1), vert, par;  // DFS number, vertex by number, DFS parent (number)
    vector<vector<int>> pred(n);
    for (int u = 0; u < n; u++)
        for (int v : g[u]) pred[v].push_back(u);
    vector<pair<int, int>> stk = {{root, 0}};
    num[root] = 0, vert.push_back(root), par.push_back(-1);
    while (!stk.empty()) {
        auto& [v, i] = stk.back();
        if (i == (int)g[v].size()) {
            stk.pop_back();
            continue;
        }
        int w = g[v][i++];
        if (num[w] != -1) continue;
        num[w] = (int)vert.size(), vert.push_back(w), par.push_back(num[v]);
        stk.push_back({w, 0});
    }
    // From here on vertices are DFS numbers.
    int cnt = (int)vert.size();
    vector<int> sdom(cnt), idom(cnt), dsu(cnt), label(cnt), path;
    vector<vector<int>> bucket(cnt);
    iota(sdom.begin(), sdom.end(), 0);
    iota(dsu.begin(), dsu.end(), 0);
    iota(label.begin(), label.end(), 0);
    // eval(v): the vertex with the smallest sdom on the forest path from v up to (not
    // including) its root; path compression keeps label[x] = that minimum from x up.
    auto eval = [&](int v) {
        path.clear();
        for (int x = v; dsu[x] != x; x = dsu[x]) path.push_back(x);
        if (path.empty()) return v;
        int top = path.back();
        for (int j = (int)path.size() - 2; j >= 0; j--) {
            int x = path[j], p = dsu[x];
            if (sdom[label[p]] < sdom[label[x]]) label[x] = label[p];
            dsu[x] = top;
        }
        return label[v];
    };
    for (int w = cnt - 1; w > 0; w--) {
        for (int u : pred[vert[w]]) {
            if (num[u] == -1) continue;
            sdom[w] = min(sdom[w], sdom[eval(num[u])]);
        }
        bucket[sdom[w]].push_back(w);
        dsu[w] = par[w];
        for (int v : bucket[par[w]]) {
            int u = eval(v);
            idom[v] = sdom[u] < sdom[v] ? u : par[w];
        }
        bucket[par[w]].clear();
    }
    for (int w = 1; w < cnt; w++)
        if (idom[w] != sdom[w]) idom[w] = idom[idom[w]];
    vector<int> res(n, -1);
    res[root] = root;
    for (int w = 1; w < cnt; w++) res[vert[w]] = vert[idom[w]];
    return res;
}
