/**
 * Title: Cartesian Tree
 * Description: Binary tree of an array: the root is the minimum, its left subtree is the
 *   Cartesian tree of the part before it, the right subtree of the part after it (so an
 *   in-order walk gives back the array). Equal values: the leftmost one is the ancestor.
 *   Subtree of v = a contiguous range of indices on which a[v] is the minimum.
 * Usage:
 *   CartesianTree ct = cartesian_tree(a);                 // min at the root
 *   CartesianTree mx = cartesian_tree(a, greater<int>()); // max at the root
 *   ct.root;  ct.parent[v];  ct.left[v];  ct.right[v];    // -1 = none (root = -1 iff empty)
 * Complexity: O(n).
 */
#pragma once

struct CartesianTree {
    int root;
    vector<int> parent, left, right;
};

template <class T, class Cmp = less<T>>
CartesianTree cartesian_tree(const vector<T>& a, Cmp cmp = Cmp()) {
    int n = (int)a.size();
    CartesianTree ct{-1, vector<int>(n, -1), vector<int>(n, -1), vector<int>(n, -1)};
    vector<int> spine;  // right spine of the tree built so far, top = deepest
    for (int i = 0; i < n; i++) {
        int last = -1;
        while (!spine.empty() && cmp(a[i], a[spine.back()])) last = spine.back(), spine.pop_back();
        if (last != -1) ct.left[i] = last, ct.parent[last] = i;
        if (!spine.empty()) ct.right[spine.back()] = i, ct.parent[i] = spine.back();
        spine.push_back(i);
    }
    if (n) ct.root = spine[0];
    return ct;
}
