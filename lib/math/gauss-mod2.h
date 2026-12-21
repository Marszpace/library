/**
 * Title: Gaussian Elimination over GF(2) (bitset)
 * Description: Bit-packed matrix over GF(2) (rows of 64-bit words, flat storage) with RREF,
 *   solving A x = b with the full solution space, rank, determinant, inverse and product.
 *   Row operations work on whole words, so everything is 64 times faster than gauss-mod.
 * Usage:
 *   BitMatrix a(n, m);                       // zeros
 *   a.set(i, j, 1);  a.get(i, j);  a.flip(i, j);
 *   vector<int> piv = row_reduce_mod2(a);    // a becomes its RREF; optional (cols, reduced)
 *   int r = rank_mod2(a);  int d = determinant_mod2(a);   // d is 0 or 1
 *   auto inv = inverse_mod2(a);              // optional<BitMatrix>
 *   auto sol = solve_linear_mod2(a, b);      // b is vector<bool>; optional<LinearSolutionMod2>
 *   sol->x;  sol->kernel;                    // one solution, basis of {v : a v = 0}
 *   BitMatrix c = matrix_product_mod2(a, b);
 * Complexity: row_reduce O(r n m / 64) for rank r; inverse O(n^3 / 64);
 *   product O(n m k / 64). Memory n * ceil(m / 64) words.
 * Notes: For a tall matrix (n >> m) the rank is cheaper on the transpose. With
 *   reduced = false only the rows below each pivot are cleared (row echelon form), which
 *   is enough for rank and determinant and about twice as fast.
 */
#pragma once
#include <cassert>

struct BitMatrix {
    using ull = unsigned long long;
    int n, m, w;  // w = words per row
    vector<ull> bits;

    BitMatrix(int n_ = 0, int m_ = 0) : n(n_), m(m_), w((m_ + 63) / 64), bits((size_t)n_ * w, 0) {}

    ull* row(int i) { return bits.data() + (size_t)i * w; }
    const ull* row(int i) const { return bits.data() + (size_t)i * w; }
    bool get(int i, int j) const { return row(i)[j >> 6] >> (j & 63) & 1; }
    void set(int i, int j, bool v) {
        ull bit = 1ULL << (j & 63);
        if (v) row(i)[j >> 6] |= bit;
        else row(i)[j >> 6] &= ~bit;
    }
    void flip(int i, int j) { row(i)[j >> 6] ^= 1ULL << (j & 63); }
    void xor_row(int dst, int src, int from_word = 0) {
        ull* d = row(dst);
        const ull* s = row(src);
        for (int k = from_word; k < w; k++) d[k] ^= s[k];
    }
    void swap_rows(int i, int j) {
        if (i != j) swap_ranges(row(i), row(i) + w, row(j));
    }
};

inline vector<int> row_reduce_mod2(BitMatrix& a, int cols = -1, bool reduced = true) {
    if (cols < 0) cols = a.m;
    vector<int> piv;
    for (int c = 0, r = 0; c < cols && r < a.n; c++) {
        int p = r;
        while (p < a.n && !a.get(p, c)) p++;
        if (p == a.n) continue;
        a.swap_rows(p, r);
        for (int i = reduced ? 0 : r + 1; i < a.n; i++)
            if (i != r && a.get(i, c)) a.xor_row(i, r, c >> 6);
        piv.push_back(c);
        r++;
    }
    return piv;
}

inline int rank_mod2(BitMatrix a) {
    return (int)row_reduce_mod2(a, -1, false).size();
}

inline int determinant_mod2(BitMatrix a) {
    assert(a.n == a.m);
    int n = a.n;
    return rank_mod2(std::move(a)) == n;
}

inline optional<BitMatrix> inverse_mod2(const BitMatrix& a) {
    assert(a.n == a.m);
    int n = a.n;
    BitMatrix aug(n, 2 * n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            if (a.get(i, j)) aug.set(i, j, 1);
        aug.set(i, n + i, 1);
    }
    if ((int)row_reduce_mod2(aug, n).size() < n) return nullopt;
    BitMatrix inv(n, n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (aug.get(i, n + j)) inv.set(i, j, 1);
    return inv;
}

struct LinearSolutionMod2 {
    vector<bool> x;               // one solution
    vector<vector<bool>> kernel;  // basis of the null space of A
};

inline optional<LinearSolutionMod2> solve_linear_mod2(const BitMatrix& a, const vector<bool>& b) {
    int n = a.n, m = a.m;
    assert((int)b.size() == n);
    BitMatrix aug(n, m + 1);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++)
            if (a.get(i, j)) aug.set(i, j, 1);
        aug.set(i, m, b[i]);
    }
    vector<int> piv = row_reduce_mod2(aug, m);
    int r = (int)piv.size();
    for (int i = r; i < n; i++)
        if (aug.get(i, m)) return nullopt;
    LinearSolutionMod2 sol;
    sol.x.assign(m, false);
    for (int i = 0; i < r; i++) sol.x[piv[i]] = aug.get(i, m);
    vector<char> is_pivot(m, 0);
    for (int c : piv) is_pivot[c] = 1;
    for (int f = 0; f < m; f++) {
        if (is_pivot[f]) continue;
        vector<bool> v(m, false);  // x_f = 1, other free variables 0
        v[f] = true;
        for (int i = 0; i < r; i++) v[piv[i]] = aug.get(i, f);
        sol.kernel.push_back(std::move(v));
    }
    return sol;
}

inline BitMatrix matrix_product_mod2(const BitMatrix& a, const BitMatrix& b) {
    assert(a.m == b.n);
    BitMatrix c(a.n, b.m);
    for (int i = 0; i < a.n; i++) {
        BitMatrix::ull* dst = c.row(i);
        for (int k = 0; k < a.m; k++) {
            if (!a.get(i, k)) continue;
            const BitMatrix::ull* src = b.row(k);
            for (int t = 0; t < c.w; t++) dst[t] ^= src[t];
        }
    }
    return c;
}
