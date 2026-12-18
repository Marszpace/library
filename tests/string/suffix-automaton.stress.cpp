#include "test-utils.h"
#include "string/suffix-automaton.h"

string rand_word(int lo, int hi, int k) {
    string w(test::rand_int(lo, hi), 'a');
    for (char& c : w) c = char('a' + test::rand_int(0, k - 1));
    return w;
}

int main() {
    for (long long it = 0; it < test::iters(2000); it++) {
        int k = test::rand_int(1, 3);
        string s = rand_word(0, 25, k);
        SuffixAutomaton<3, 'a'> sa(s);
        int n = (int)s.size();
        CHECK((int)sa.st.size() <= max(n + 1, 2 * n - 1));  // 2n - 1 for n >= 2
        set<string> subs;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j <= n; j++) subs.insert(s.substr(i, j - i));
        CHECK_EQ(sa.distinct_substrings(), (long long)subs.size());
        sa.count_occurrences();
        for (int q = 0; q < 10; q++) {
            string t = rand_word(1, 5, k);
            long long c = 0;
            for (int p = 0; p + (int)t.size() <= n; p++) c += s.compare(p, t.size(), t) == 0;
            CHECK_EQ(sa.occurrences(t), c);
            CHECK_EQ(sa.walk(t) != -1, c > 0);
            // longest common substring with t
            string u = rand_word(0, 12, k + 1);  // may contain a letter absent from s
            int best = 0;
            for (int i = 0; i < (int)u.size(); i++)
                for (int j = i + 1; j <= (int)u.size(); j++)
                    if (subs.count(u.substr(i, j - i))) best = max(best, j - i);
            auto [len, end] = sa.longest_common_substring(u);
            CHECK_EQ(len, best);
            if (len) CHECK(subs.count(u.substr(end - len, len)));
        }
    }
    test::pass();
}
