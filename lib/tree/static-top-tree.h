/**
 * Title: Static Top Tree
 * Description: Tree DP with point updates in O(log n): the tree (rooted at root) is cut
 *   into heavy paths, and clusters are merged in a balanced binary tree of depth O(log n).
 *   Values live on vertices (for values on edges, subdivide every edge into a vertex).
 *   The spec S describes two kinds of clusters:
 *     Path:  a piece of a heavy path, with everything hanging off it. It has a top end (the
 *            side towards the root) and maybe a hole at the bottom end, where the rest of
 *            the heavy path attaches.
 *     Point: some light subtrees hanging from the same vertex, merged.
 *   and five operations (S may keep the problem data, e.g. in vectors):
 *     Path vertex(int v);                      // v alone (no light children)
 *     Path add_vertex(const Point& p, int v);  // v with its light children p
 *     Path compress(const Path& top, const Path& bottom);   // bottom hangs in top's hole
 *     Point rake(const Point& a, const Point& b);           // commutative, associative
 *     Point to_point(const Path& p);           // a closed light subtree, seen from its parent
 *   With Reroot = true, query_root(r) gives the Path of the whole tree rooted at any r: the
 *   tree also keeps every Path cluster read from bottom to top (compress(rev b, rev a)).
 * Usage:
 *   StaticTopTree<Spec> tt(adj, root, spec);  // StaticTopTree<Spec, true> for query_root
 *   tt.spec.a[v] = x;  tt.update(v);          // change v's data, then recompute
 *   tt.all();                                 // Path of the whole tree, rooted at root
 *   tt.query_root(r);                         // rooted at r (Reroot = true)
 * Complexity: build O(n); update and query_root O(log n) spec operations.
 * Notes: Path and Point must be default-constructible. Recursion depth is O(log^2 n).
 */
#pragma once

template <class S, bool Reroot = false>
struct StaticTopTree {
    using Path = typename S::Path;
    using Point = typename S::Point;
    enum Kind : char { VERTEX, ADD_VERTEX, COMPRESS, RAKE, TO_POINT };
    struct Node {
        Kind kind;
        int l, r, parent, v;  // children (or -1), parent node (-1 at the root), vertex
    };
    S spec;
    int n, root_node;
    vector<Node> nodes;
    vector<Path> fwd, rev;  // Path clusters: top to bottom, and (Reroot) bottom to top
    vector<Point> pt;       // Point clusters
    vector<int> vertex_node;

    StaticTopTree(const vector<vector<int>>& adj, int root, S spec_)
        : spec(std::move(spec_)), n((int)adj.size()), vertex_node(n) {
        parent.assign(n, -1), heavy.assign(n, -1), sz.assign(n, 1);
        vector<int> order = {root};
        for (int i = 0; i < (int)order.size(); i++)
            for (int c : adj[order[i]])
                if (c != parent[order[i]]) parent[c] = order[i], order.push_back(c);
        children.assign(n, {});
        for (int i = n - 1; i > 0; i--) {
            int v = order[i], p = parent[v];
            sz[p] += sz[v], children[p].push_back(v);
            if (heavy[p] == -1 || sz[v] > sz[heavy[p]]) heavy[p] = v;
        }
        root_node = build_path(root);
    }

    void update(int v) {
        for (int k = vertex_node[v]; k != -1; k = nodes[k].parent) pull(k);
    }

    Path all() const { return fwd[root_node]; }

    Path query_root(int r) {
        static_assert(Reroot, "query_root needs StaticTopTree<S, true>");
        vector<int> path;  // top-tree nodes from the root down to r's vertex node
        for (int k = vertex_node[r]; k != -1; k = nodes[k].parent) path.push_back(k);
        reverse(path.begin(), path.end());
        // Outside the current Path cluster: `up` = the rest of the tree above its top end
        // (read bottom to top), `down` = what hangs in its bottom hole (top to bottom).
        // Inside a rake tree of vertex v: `others` = everything at v except this subtree,
        // except v itself and v's `up` (kept in ctx_v, ctx_up).
        optional<Path> up, down, ctx_up;
        optional<Point> others;
        int ctx_v = -1;
        for (int i = 0; i + 1 < (int)path.size(); i++) {
            const Node& x = nodes[path[i]];
            int next = path[i + 1];
            if (x.kind == COMPRESS) {
                if (next == x.l) {
                    down = down ? spec.compress(fwd[x.r], *down) : fwd[x.r];
                } else {
                    up = up ? spec.compress(rev[x.l], *up) : rev[x.l];
                }
            } else if (x.kind == ADD_VERTEX) {  // r is in a light subtree of x.v
                others = down ? optional<Point>(spec.to_point(*down)) : nullopt;
                ctx_v = x.v, ctx_up = up;
            } else if (x.kind == RAKE) {
                int sib = next == x.l ? x.r : x.l;
                others = others ? spec.rake(*others, pt[sib]) : pt[sib];
            } else {  // TO_POINT: entering the heavy path of a light child of ctx_v
                Path at_v = others ? spec.add_vertex(*others, ctx_v) : spec.vertex(ctx_v);
                up = ctx_up ? spec.compress(at_v, *ctx_up) : at_v;
                down = nullopt;
            }
        }
        const Node& x = nodes[path.back()];
        optional<Point> light;
        if (x.kind == ADD_VERTEX) light = pt[x.l];
        if (down) {
            Point d = spec.to_point(*down);
            light = light ? spec.rake(*light, d) : d;
        }
        Path res = light ? spec.add_vertex(*light, r) : spec.vertex(r);
        return up ? spec.compress(res, *up) : res;
    }

private:
    vector<int> parent, heavy, sz;
    vector<vector<int>> children;

    int make(Kind kind, int l, int r, int v) {
        nodes.push_back(Node{kind, l, r, -1, v});
        fwd.emplace_back(), pt.emplace_back();
        if (Reroot) rev.emplace_back();
        int k = (int)nodes.size() - 1;
        if (l != -1) nodes[l].parent = k;
        if (r != -1) nodes[r].parent = k;
        pull(k);
        return k;
    }

    void pull(int k) {
        const Node& x = nodes[k];
        switch (x.kind) {
            case VERTEX: fwd[k] = spec.vertex(x.v); break;
            case ADD_VERTEX: fwd[k] = spec.add_vertex(pt[x.l], x.v); break;
            case COMPRESS:
                fwd[k] = spec.compress(fwd[x.l], fwd[x.r]);
                if (Reroot) rev[k] = spec.compress(rev[x.r], rev[x.l]);
                break;
            case RAKE: pt[k] = spec.rake(pt[x.l], pt[x.r]); break;
            case TO_POINT: pt[k] = spec.to_point(fwd[x.l]); break;
        }
        if (Reroot && (x.kind == VERTEX || x.kind == ADD_VERTEX)) rev[k] = fwd[k];  // symmetric
    }

    // Balanced merge: split where the prefix weight crosses half, so depth stays O(log n).
    int merge(const vector<int>& ids, const vector<int>& w, int lo, int hi, Kind kind) {
        if (hi - lo == 1) return ids[lo];
        long long total = 0, pre = 0;
        for (int i = lo; i < hi; i++) total += w[i];
        int m = lo + 1;
        for (int i = lo; i < hi - 1; i++) {
            pre += w[i];
            m = i + 1;
            if (2 * pre >= total) break;
        }
        int a = merge(ids, w, lo, m, kind), b = merge(ids, w, m, hi, kind);
        return make(kind, a, b, -1);
    }

    int build_path(int top) {
        vector<int> ids, w;
        for (int v = top; v != -1; v = heavy[v]) {
            vector<int> lids, lw;
            for (int c : children[v]) {
                if (c == heavy[v]) continue;
                int h = build_path(c);
                lids.push_back(make(TO_POINT, h, -1, -1)), lw.push_back(sz[c]);
            }
            int k = lids.empty() ? make(VERTEX, -1, -1, v)
                                 : make(ADD_VERTEX, merge(lids, lw, 0, (int)lids.size(), RAKE), -1, v);
            vertex_node[v] = k;
            ids.push_back(k), w.push_back(sz[v] - (heavy[v] == -1 ? 0 : sz[heavy[v]]));
        }
        return merge(ids, w, 0, (int)ids.size(), COMPRESS);
    }
};
