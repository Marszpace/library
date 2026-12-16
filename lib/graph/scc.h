/**
 * Title: Strongly Connected Components (Tarjan)
 * Description: Component ids in topological order of the condensation: every edge u -> v
 *   has comp[u] <= comp[v].
 * Usage:
 *   vector<vector<int>> g(n);                    // g[u] = out-neighbours
 *   SCC scc(g);
 *   scc.count;  scc.comp[v];
 *   vector<vector<int>> groups = scc.groups();   // vertices of each component
 *   vector<vector<int>> dag = scc.dag(g);        // condensation, edges deduplicated
 * Complexity: O(n + m).
 * Notes: Recursive DFS (depth up to n): fine with the usual 256 MB+ stack on CF/AtCoder.
 */
#pragma once

struct SCC {
    int n, count = 0;
    vector<int> comp;

    SCC(const vector<vector<int>>& g) : n((int)g.size()), comp(n, -1) {
        vector<int> ord(n, -1), low(n), stk;
        vector<char> on_stack(n, false);
        int timer = 0;
        auto dfs = [&](auto&& self, int u) -> void {
            ord[u] = low[u] = timer++;
            stk.push_back(u), on_stack[u] = true;
            for (int v : g[u]) {
                if (ord[v] == -1) self(self, v), low[u] = min(low[u], low[v]);
                else if (on_stack[v]) low[u] = min(low[u], ord[v]);
            }
            if (low[u] == ord[u]) {  // u is the root of a component: pop it
                while (true) {
                    int v = stk.back();
                    stk.pop_back(), on_stack[v] = false;
                    comp[v] = count;
                    if (v == u) break;
                }
                count++;
            }
        };
        for (int v = 0; v < n; v++) {
            if (ord[v] == -1) dfs(dfs, v);
        }
        // Tarjan finishes components in reverse topological order.
        for (int& c : comp) c = count - 1 - c;
    }

    vector<vector<int>> groups() const {
        vector<vector<int>> res(count);
        for (int v = 0; v < n; v++) res[comp[v]].push_back(v);
        return res;
    }

    vector<vector<int>> dag(const vector<vector<int>>& g) const {
        vector<vector<int>> res(count);
        for (int u = 0; u < n; u++) {
            for (int v : g[u]) {
                if (comp[u] != comp[v]) res[comp[u]].push_back(comp[v]);
            }
        }
        for (auto& adj : res) {
            sort(adj.begin(), adj.end());
            adj.erase(unique(adj.begin(), adj.end()), adj.end());
        }
        return res;
    }
};
