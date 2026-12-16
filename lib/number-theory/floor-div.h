/**
 * Title: Floor / Ceil Division and Quotient Blocks
 * Description: floor_div and ceil_div round correctly for negative operands (C++ '/'
 *   truncates toward zero). quotient_blocks(n) splits [1, n] into maximal ranges where
 *   floor(n / i) is constant: the basis of O(sqrt n) sums like sum_{i<=n} f(floor(n/i)).
 * Usage:
 *   floor_div(-7, 2) == -4;   ceil_div(-7, 2) == -3;   ceil_div(7, 2) == 4;
 *   for (auto [q, l, r] : quotient_blocks(n)) { ... }  // floor(n / i) == q for l <= i < r
 *   // blocks come in increasing i, i.e. decreasing q
 * Complexity: O(1) per division; quotient_blocks O(sqrt n) time and size.
 */
#pragma once
#include <cassert>

long long floor_div(long long a, long long b) {
    assert(b != 0);
    return a / b - ((a % b != 0) && ((a < 0) != (b < 0)));
}

long long ceil_div(long long a, long long b) {
    assert(b != 0);
    return a / b + ((a % b != 0) && ((a < 0) == (b < 0)));
}

vector<array<long long, 3>> quotient_blocks(long long n) {
    vector<array<long long, 3>> res;
    for (long long l = 1; l <= n;) {
        long long q = n / l, r = n / q + 1;  // last i with n / i == q is n / q
        res.push_back({q, l, r});
        l = r;
    }
    return res;
}
