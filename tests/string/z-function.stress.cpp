#include "test-utils.h"
#include "string/z-function.h"

int main() {
    for (long long it = 0; it < test::iters(5000); it++) {
        int n = test::rand_int(0, 40), sigma = test::rand_int(1, 3);
        vector<int> s(n);
        for (auto& c : s) c = test::rand_int(0, sigma - 1) * 1000000007LL % 1000000000;
        auto z = z_function(s);
        for (int i = 0; i < n; i++) {
            int k = 0;
            while (i + k < n && s[k] == s[i + k]) k++;
            CHECK_EQ(z[i], k);
        }
    }
    CHECK(z_function(string()).empty());
    CHECK_EQ(z_function(string("aaaaa")), (vector<int>{5, 4, 3, 2, 1}));
    CHECK_EQ(z_function(string("abacaba")), (vector<int>{7, 0, 1, 0, 3, 0, 1}));
    test::pass();
}
