/**
 * Title: Determinant modulo an Arbitrary Integer
 * Description: det(A) mod m for any m >= 1 (composite allowed). Division is not available,
 *   so each column is cleared by running Euclid's algorithm on pairs of rows: subtract
 *   a multiple of one row from the other and swap, until one entry is zero.
 * Usage:
 *   vector<vector<long long>> a(n, vector<long long>(n));   // entries may be negative
 *   long long d = determinant_any_mod(a, m);                 // in [0, m)
 * Complexity: O(n^3 + n^2 log m).
 * Notes: Needs m < 2^32 (products of two residues fit in 64 bits). For a prime modulus,
 *   determinant() from gauss-mod is simpler and a bit faster.
 */
#pragma once
#include <cassert>

using ull = unsigned long long;

inline long long determinant_any_mod(vector<vector<long long>> a, long long m) {
    assert(1 <= m && m < (1LL << 32));
    int n = (int)a.size();
    vector<vector<ull>> b(n, vector<ull>(n));
    for (int i = 0; i < n; i++) {
        assert((int)a[i].size() == n);
        for (int j = 0; j < n; j++) b[i][j] = (ull)((a[i][j] % m + m) % m);
    }
    ull mod = (ull)m, det = 1 % mod;
    bool negative = false;
    for (int c = 0; c < n; c++) {
        for (int i = c + 1; i < n; i++) {
            // Euclid on (b[c][c], b[i][c]); afterwards b[i][c] == 0.
            while (b[i][c] != 0) {
                ull q = b[c][c] / b[i][c];
                if (q != 0) {
                    for (int j = c; j < n; j++) {
                        ull t = q * b[i][j] % mod;
                        b[c][j] = b[c][j] >= t ? b[c][j] - t : b[c][j] + mod - t;
                    }
                }
                swap(b[c], b[i]);
                negative = !negative;
            }
        }
        det = det * b[c][c] % mod;
        if (det == 0) return 0;
    }
    return (long long)(negative && det ? mod - det : det);
}
