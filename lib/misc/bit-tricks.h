/**
 * Title: Bit Tricks
 * Description: Subset and superset enumeration, k-subsets in increasing order (Gosper's
 *   hack), and the reflected Gray code.
 *   Submasks: s = (s - 1) & mask steps down through the submasks of mask.
 *   Supermasks: s = (s + 1) | mask steps up through the supermasks.
 *   Gosper: x + lowbit(x) moves the lowest block of ones up by one place, then the rest of
 *   that block is refilled at the bottom.
 * Usage:
 *   for_each_submask(mask, [&](unsigned long long s) { ... });     // mask down to 0
 *   for_each_supermask(mask, n, [&](unsigned long long s) { ... }); // supersets in n bits
 *   for_each_combination(n, k, [&](unsigned long long s) { ... });  // popcount k, increasing
 *   next_combination(x);                     // next larger with the same popcount, x > 0
 *   gray_code(i);  gray_decode(g);           // consecutive codes differ in one bit
 *   // C++20 <bit>: popcount(x), countr_zero(x), countl_zero(x), bit_width(x), has_single_bit(x)
 *   //              (all on unsigned types); __lg(x) = bit_width(x) - 1
 * Complexity: O(1) per mask produced. Submasks of all masks of n bits: 3^n in total.
 * Notes: n <= 63.
 */
#pragma once

template <class F>
void for_each_submask(unsigned long long mask, F f) {
    for (unsigned long long s = mask;; s = (s - 1) & mask) {
        f(s);
        if (s == 0) break;
    }
}

template <class F>
void for_each_supermask(unsigned long long mask, int n, F f) {
    for (unsigned long long s = mask; s < (1ULL << n); s = (s + 1) | mask) f(s);
}

inline unsigned long long next_combination(unsigned long long x) {
    unsigned long long low = x & (0 - x), up = x + low;
    return up | (((x ^ up) >> 2) / low);  // the bits of the old block that moved, refilled at the bottom
}

template <class F>
void for_each_combination(int n, int k, F f) {
    if (k > n) return;
    if (k == 0) {
        f(0ULL);
        return;
    }
    for (unsigned long long x = (1ULL << k) - 1; x < (1ULL << n); x = next_combination(x)) f(x);
}

inline unsigned long long gray_code(unsigned long long i) { return i ^ (i >> 1); }

inline unsigned long long gray_decode(unsigned long long g) {
    for (int shift = 1; shift < 64; shift <<= 1) g ^= g >> shift;  // prefix xor from the top
    return g;
}
