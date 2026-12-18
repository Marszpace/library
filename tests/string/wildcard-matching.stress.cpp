#include "test-utils.h"
#include "string/wildcard-matching.h"

int main() {
    CHECK(wildcard_matching("ab", "abc").empty());
    for (long long it = 0; it < test::iters(2000); it++) {
        int n = test::rand_int(1, it % 10 == 0 ? 300 : 20), m = test::rand_int(1, n), k = test::rand_int(1, 3);
        auto gen = [&](int len) {
            string w(len, 'a');
            for (char& c : w) c = test::rand_int(0, 3) == 0 ? '*' : char('a' + test::rand_int(0, k - 1));
            return w;
        };
        string s = gen(n), t = gen(m);
        auto ok = wildcard_matching(s, t);
        CHECK_EQ((int)ok.size(), n - m + 1);
        for (int i = 0; i <= n - m; i++) {
            bool match = true;
            for (int j = 0; j < m; j++) match &= s[i + j] == '*' || t[j] == '*' || s[i + j] == t[j];
            CHECK_EQ((bool)ok[i], match);
        }
    }
    test::pass();
}
