#include "test-utils.h"
#include "string/manacher.h"

int main() {
    for (long long it = 0; it < test::iters(5000); it++) {
        int n = test::rand_int(0, 40), sigma = test::rand_int(1, 3);
        string s(n, 'a');
        for (auto& c : s) c = char('a' + test::rand_int(0, sigma - 1));
        auto pal = manacher(s);
        CHECK_EQ((int)pal.size(), max(0, 2 * n - 1));
        auto is_pal = [&](int l, int r) {
            for (int i = l, j = r - 1; i < j; i++, j--) {
                if (s[i] != s[j]) return false;
            }
            return true;
        };
        for (int c = 0; c < 2 * n - 1; c++) {
            // grow from the center while still a palindrome
            int l = (c + 1) / 2, r = c / 2 + 1;  // c even: [c/2, c/2 + 1); c odd: empty gap
            if (c & 1) l = r = c / 2 + 1;
            while (l > 0 && r < n && s[l - 1] == s[r]) l--, r++;
            CHECK_EQ(pal[c], r - l);
        }
        for (int l = 0; l < n; l++) {
            for (int r = l + 1; r <= n; r++) CHECK_EQ(pal[l + r - 1] >= r - l, is_pal(l, r));
        }
    }
    CHECK_EQ(manacher(string("abaaba")), (vector<int>{1, 0, 3, 0, 1, 6, 1, 0, 3, 0, 1}));
    CHECK_EQ(manacher(vector<int>{7}), vector<int>{1});
    test::pass();
}
