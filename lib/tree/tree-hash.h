/**
 * Title: Tree Isomorphism (canonical ids)
 * Description: Gives every rooted subtree an integer id such that two rooted trees get the
 *   same id iff they are isomorphic (ids are exact, not random hashes): a subtree's id is
 *   the id of the sorted list of its children's ids. Ids are shared by all calls on one
 *   TreeHasher, so trees can be compared with each other. Unrooted trees are compared by
 *   rooting them at their center(s).
 * Usage:
 *   TreeHasher h;
 *   vector<int> id = h.rooted(adj, root); // id[v]: class of the subtree of v
 *   int a = h.unrooted(adj1), b = h.unrooted(adj2);   // a == b iff the trees are isomorphic
 * Complexity: O(n log n).
 */
#pragma once

struct TreeHasher {
    map<vector<int>, int> ids;

    int id_of(const vector<int>& key) { return ids.emplace(key, (int)ids.size()).first->second; }

    // Ids of all subtrees when rooted at root. Vertices in `cut` are treated as absent.
    vector<int> rooted(const vector<vector<int>>& adj, int root, int cut = -1) {
        int n = (int)adj.size();
        vector<int> parent(n, -1), order = {root}, id(n, -1);
        for (int i = 0; i < (int)order.size(); i++)
            for (int c : adj[order[i]])
                if (c != parent[order[i]] && c != cut) parent[c] = order[i], order.push_back(c);
        vector<vector<int>> kids(n);
        for (int i = (int)order.size() - 1; i >= 0; i--) {
            int v = order[i];
            sort(kids[v].begin(), kids[v].end());
            id[v] = id_of(kids[v]);
            if (i > 0) kids[parent[v]].push_back(id[v]);
            vector<int>().swap(kids[v]);
        }
        return id;
    }

    // Class of an unrooted tree (n >= 1).
    int unrooted(const vector<vector<int>>& adj) {
        vector<int> c = centers(adj);
        if (c.size() == 1) return rooted(adj, c[0])[c[0]];
        // Two centers: hash both halves of the central edge; -1 marks the two-center case.
        int a = rooted(adj, c[0], c[1])[c[0]], b = rooted(adj, c[1], c[0])[c[1]];
        return id_of({-1, min(a, b), max(a, b)});
    }

    static vector<int> centers(const vector<vector<int>>& adj) {
        int n = (int)adj.size(), left = n;
        vector<int> deg(n), layer;
        for (int v = 0; v < n; v++) {
            deg[v] = (int)adj[v].size();
            if (deg[v] <= 1) layer.push_back(v);
        }
        while (left > 2) {  // peel leaves layer by layer
            vector<int> next;
            left -= (int)layer.size();
            for (int v : layer)
                for (int u : adj[v])
                    if (--deg[u] == 1) next.push_back(u);
            layer = std::move(next);
        }
        return layer;
    }
};
