#include "test-utils.h"
#include "string/eertree.h"

bool is_pal(const string& s) { return equal(s.begin(), s.end(), s.rbegin()); }

int main() {
    for (long long it = 0; it < test::iters(2000); it++) {
        int k = test::rand_int(1, 3);
        string s(test::rand_int(0, 30), 'a');
        for (char& c : s) c = char('a' + test::rand_int(0, k - 1));
        Eertree<3, 'a'> et(s);
        int n = (int)s.size();
        // brute: distinct palindromes in order of first end position
        vector<string> order;
        set<string> seen;
        for (int j = 1; j <= n; j++)
            for (int i = j - 1; i >= 0; i--) {
                string p = s.substr(i, j - i);
                if (is_pal(p) && !seen.count(p)) seen.insert(p), order.push_back(p);
            }
        CHECK_EQ(et.distinct(), (int)order.size());
        // node strings from par / next
        int nodes = (int)et.len.size();
        vector<string> str(nodes);
        for (int v = 2; v < nodes; v++) {
            int p = et.par[v];
            for (int c = 0; c < 3; c++)
                if (et.next[p][c] == v) str[v] = et.len[v] == 1 ? string(1, char('a' + c)) : char('a' + c) + str[p] + char('a' + c);
            CHECK_EQ((int)str[v].size(), et.len[v]);
        }
        auto occ = et.occurrences();
        for (int v = 2; v < nodes; v++) {
            CHECK_EQ(str[v], order[v - 2]);  // creation order = first end position
            int l = et.link[v];
            string best = "";
            for (int len = et.len[v] - 1; len >= 1 && best.empty(); len--)
                if (is_pal(str[v].substr(et.len[v] - len))) best = str[v].substr(et.len[v] - len);
            if (best.empty()) CHECK_EQ(l, 1);
            else CHECK_EQ(str[l], best);
            long long c = 0;
            for (int p = 0; p + et.len[v] <= n; p++) c += s.compare(p, et.len[v], str[v]) == 0;
            CHECK_EQ(occ[v], c);
        }
        for (int i = 0; i < n; i++) {
            int len = i + 1;
            while (!is_pal(s.substr(i + 1 - len, len))) len--;
            CHECK_EQ(et.len[et.suffix_node[i]], len);
        }
    }
    test::pass();
}
