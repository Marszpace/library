#include "test-utils.h"
#include "string/prefix-function.h"

string rand_str(int n, int sigma) {
    string s(n, 'a');
    for (auto& c : s) c = char('a' + test::rand_int(0, sigma - 1));
    return s;
}

int main() {
    for (long long it = 0; it < test::iters(3000); it++) {
        int sigma = test::rand_int(1, 3);
        string s = rand_str(test::rand_int(0, 30), sigma);
        int n = (int)s.size();
        auto pi = prefix_function(s);
        for (int i = 0; i < n; i++) {
            int best = 0;
            for (int k = 1; k <= i; k++) {
                if (s.substr(0, k) == s.substr(i + 1 - k, k)) best = k;
            }
            CHECK_EQ(pi[i], best);
        }
        string t = rand_str(test::rand_int(0, 40), sigma);
        vector<int> occ;
        for (int i = 0; i + n <= (int)t.size(); i++) {
            if (t.compare(i, n, s) == 0) occ.push_back(i);
        }
        CHECK_EQ(kmp_search(t, s), occ);
        // automaton: running it over t gives the longest suffix of t[0, i] that is a prefix of s
        auto aut = prefix_automaton(s, 3, 'a');
        int state = 0;
        for (int i = 0; i < (int)t.size(); i++) {
            state = aut[state][t[i] - 'a'];
            int best = 0;
            for (int k = 1; k <= min(n, i + 1); k++) {
                if (t.compare(i + 1 - k, k, s, 0, k) == 0) best = k;
            }
            CHECK_EQ(state, best);
        }
    }
    // vector<int> input with large values
    vector<int> a = {1000000000, -5, 1000000000, -5, 1000000000};
    CHECK_EQ(prefix_function(a), (vector<int>{0, 0, 1, 2, 3}));
    CHECK_EQ(kmp_search(a, vector<int>{1000000000, -5, 1000000000}), (vector<int>{0, 2}));
    // long periodic string: occurrences overlap heavily
    string big(200000, 'a');
    CHECK_EQ(kmp_search(big, string(1000, 'a')).size(), (size_t)199001);
    test::pass();
}
