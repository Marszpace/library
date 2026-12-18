#include "test-utils.h"
#include "string/lyndon.h"

bool is_lyndon(const string& w) {
    for (size_t i = 1; i < w.size(); i++)
        if (w.substr(i) + w.substr(0, i) <= w) return false;
    return !w.empty();
}

int main() {
    CHECK_EQ(lyndon_factorization(string()), vector<int>{0});
    for (long long it = 0; it < test::iters(5000); it++) {
        int k = test::rand_int(1, 3);
        string s(test::rand_int(1, 20), 'a');
        for (char& c : s) c = char('a' + test::rand_int(0, k - 1));
        auto cuts = lyndon_factorization(s);
        CHECK(cuts.front() == 0 && cuts.back() == (int)s.size());
        for (size_t i = 0; i + 1 < cuts.size(); i++) {
            CHECK(cuts[i] < cuts[i + 1]);
            string w = s.substr(cuts[i], cuts[i + 1] - cuts[i]);
            CHECK(is_lyndon(w));
            if (i) CHECK(s.substr(cuts[i - 1], cuts[i] - cuts[i - 1]) >= w);  // non-increasing
        }
        int best = 0, n = (int)s.size();
        for (int i = 1; i < n; i++)
            if (s.substr(i) + s.substr(0, i) < s.substr(best) + s.substr(0, best)) best = i;
        CHECK_EQ(min_rotation(s), best);
        vector<int> v(s.begin(), s.end());  // vector<int> input
        CHECK_EQ(min_rotation(v), best);
        CHECK_EQ(lyndon_factorization(v), cuts);
    }
    test::pass();
}
