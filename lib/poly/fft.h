/**
 * Title: Fast Fourier Transform (complex doubles)
 * Description: In-place complex FFT of power-of-two length, and convolutions of real or
 *   integer sequences. The two real inputs are packed into one complex sequence
 *   (a + i b), so a convolution costs two FFTs. Roots are built in long double, which
 *   keeps the error near the double rounding floor.
 * Usage:
 *   fft(v);  fft_inverse(v);                    // v.size() a power of two
 *   vector<double> c = convolution_real(a, b);   // c[k] = sum_{i+j=k} a[i] b[j]
 *   vector<long long> d = convolution_ll(x, y);  // rounded; exact while small (Notes)
 *   vector<long long> e = cyclic_convolution(x, y, n);  // indices mod n
 * Complexity: O(N log N), N = the power of two >= |a| + |b| - 1.
 * Notes: convolution_ll rounds correctly while (sum a_i^2 + sum b_i^2) log2(N) < ~9e14,
 *   e.g. values up to 1e6 with N = 2^20. Larger: poly/convolution-any-mod.h.
 */
#pragma once
#include <cassert>

using cplx = complex<double>;

void fft(vector<cplx>& a) {
    int n = (int)a.size();
    if (n <= 1) return;
    assert((n & (n - 1)) == 0);
    // roots[k + j] = e^(i pi j / k) for k a power of two and 0 <= j < k; grown on demand.
    static vector<complex<long double>> exact(2, 1);
    static vector<cplx> roots(2, 1);
    for (static int k = 2; k < n; k *= 2) {
        exact.resize(n), roots.resize(n);
        complex<long double> step = polar(1.0L, acosl(-1.0L) / k);
        for (int i = k; i < 2 * k; i++) roots[i] = exact[i] = i & 1 ? exact[i / 2] * step : exact[i / 2];
    }
    for (int i = 1, j = 0; i < n; i++) {  // bit-reversal permutation
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int k = 1; k < n; k *= 2)
        for (int i = 0; i < n; i += 2 * k)
            for (int j = 0; j < k; j++) {
                cplx z = roots[j + k] * a[i + j + k];
                a[i + j + k] = a[i + j] - z;
                a[i + j] += z;
            }
}

void fft_inverse(vector<cplx>& a) {  // the forward transform on reversed input, over n
    int n = (int)a.size();
    if (n <= 1) return;
    reverse(a.begin() + 1, a.end());
    fft(a);
    for (auto& x : a) x /= n;
}

vector<double> convolution_real(const vector<double>& a, const vector<double>& b) {
    if (a.empty() || b.empty()) return {};
    vector<double> res(a.size() + b.size() - 1);
    int n = 1;
    while (n < (int)res.size()) n *= 2;
    vector<cplx> in(n), out(n);
    for (size_t i = 0; i < a.size(); i++) in[i].real(a[i]);
    for (size_t i = 0; i < b.size(); i++) in[i].imag(b[i]);
    fft(in);
    for (auto& x : in) x *= x;  // (A + iB)^2 = A^2 - B^2 + 2i AB pointwise
    // Isolate 2i AB with the conjugate-symmetric partner, then transform back with the
    // index reversal folded in: out = 4i * transform(A B) up to the factor n.
    for (int i = 0; i < n; i++) out[i] = in[-i & (n - 1)] - conj(in[i]);
    fft(out);
    for (size_t i = 0; i < res.size(); i++) res[i] = imag(out[i]) / (4.0 * n);
    return res;
}

vector<long long> convolution_ll(const vector<long long>& a, const vector<long long>& b) {
    vector<double> c = convolution_real(vector<double>(a.begin(), a.end()), vector<double>(b.begin(), b.end()));
    vector<long long> res(c.size());
    for (size_t i = 0; i < c.size(); i++) res[i] = llround(c[i]);
    return res;
}

vector<long long> cyclic_convolution(const vector<long long>& a, const vector<long long>& b, int n) {
    assert(n >= 1);
    vector<long long> res(n, 0);
    vector<long long> c = convolution_ll(a, b);
    for (size_t i = 0; i < c.size(); i++) res[i % n] += c[i];
    return res;
}
