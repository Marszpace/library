/**
 * Title: Subarray Aggregates (OR / AND / gcd runs)
 * Description: For an associative op where extending a subarray can only move its value
 *   down a short chain (OR gains bits, AND loses bits, gcd drops to a divisor), the values
 *   op(a[l..r)) for a fixed right end r take O(log V) distinct values. As l decreases they
 *   form runs of equal values. push(x) extends r by one: fold x into every run, append
 *   the run of the new single element, and merge equal neighbours.
 * Usage:
 *   auto g = [](long long a, long long b) { return gcd(a, b); };
 *   SubarrayAggregates<long long, decltype(g)> sa(g);
 *   for (auto x : a) {
 *       sa.push(x);
 *       for (int k = 0; k < (int)sa.runs.size(); k++) {
 *           auto [l0, v] = sa.runs[k];   // op(a[l..r)) = v for l in [l0, sa.run_end(k))
 *       }
 *   }
 * Complexity: push O(log V) op calls (plus the cost of op).
 * Notes: Needs equal values to be contiguous in l, which holds for OR, AND, gcd and lcm
 *   (lcm: values grow, so cap them first). Not for +, min or max (n distinct values).
 */
#pragma once

template <class T, class Op>
struct SubarrayAggregates {
    Op op;
    int r = 0;                  // elements pushed so far
    vector<pair<int, T>> runs;  // (first l, value of a[l..r)) by increasing l; covers [0, r)

    explicit SubarrayAggregates(Op op_) : op(op_) {}

    void push(const T& x) {
        for (auto& run : runs) run.second = op(run.second, x);
        runs.push_back({r++, x});
        size_t kept = 0;
        for (size_t k = 0; k < runs.size(); k++)
            if (kept == 0 || !(runs[kept - 1].second == runs[k].second)) runs[kept++] = runs[k];
        runs.resize(kept);
    }

    int run_end(int k) const { return k + 1 < (int)runs.size() ? runs[k + 1].first : r; }
};
