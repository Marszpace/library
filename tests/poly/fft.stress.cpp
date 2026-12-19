#include "test-utils.h"
#include "poly/fft.h"

long long rnd(long long lo, long long hi) { return test::rand_int(lo, hi); }

int main() {
    for (int it = 0; it < test::iters(400); it++) {
        int n = (int)rnd(0, it % 10 ? 70 : 1000), m = (int)rnd(0, it % 10 ? 70 : 1000);
        long long lim = it % 3 ? 1000 : 1000000;
        vector<long long> a(n), b(m);
        for (auto& x : a) x = rnd(-lim, lim);
        for (auto& x : b) x = rnd(-lim, lim);
        vector<long long> want(n && m ? n + m - 1 : 0, 0);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++) want[i + j] += a[i] * b[j];
        CHECK(convolution_ll(a, b) == want);
        if (n && m) {
            int len = (int)rnd(1, n + m + 3);
            vector<long long> cyc(len, 0);
            for (size_t k = 0; k < want.size(); k++) cyc[k % len] += want[k];
            CHECK(cyclic_convolution(a, b, len) == cyc);
        }
        vector<double> x(n), y(m);  // real inputs: small error
        for (auto& v : x) v = test::rand_real(-1, 1);
        for (auto& v : y) v = test::rand_real(-1, 1);
        auto z = convolution_real(x, y);
        CHECK_EQ(z.size(), want.size());
        for (size_t k = 0; k < z.size(); k++) {
            double s = 0;
            for (int i = 0; i < n; i++)
                if ((int)k - i >= 0 && (int)k - i < m) s += x[i] * y[k - i];
            CHECK(fabs(z[k] - s) < 1e-9);
        }
    }
    for (int it = 0; it < test::iters(20); it++) {  // round trip and big exact products
        int n = 1 << rnd(0, 16);
        vector<cplx> v(n), w;
        for (auto& c : v) c = cplx(test::rand_real(-1, 1), test::rand_real(-1, 1));
        w = v;
        fft(w), fft_inverse(w);
        for (int i = 0; i < n; i++) CHECK(abs(w[i] - v[i]) < 1e-12);
    }
    vector<long long> ones(1 << 17, 1000);  // a big exact product within the stated bound
    auto c = convolution_ll(ones, ones);
    for (size_t k = 0; k < c.size(); k++) CHECK_EQ(c[k], 1000000LL * (long long)min(k + 1, c.size() - k));
    test::pass();
}
