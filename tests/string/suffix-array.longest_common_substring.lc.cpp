// problem: https://judge.yosupo.jp/problem/longest_common_substring
#include <bits/stdc++.h>
using namespace std;
#include "string/suffix-array.h"

int main() {
    string s, t;
    cin >> s >> t;
    int n = (int)s.size();
    vector<int> u(s.begin(), s.end());
    u.push_back(0);  // unique separator, so no LCP crosses it
    u.insert(u.end(), t.begin(), t.end());
    SuffixArray sf(u);
    int best = 0, a = 0, c = 0;
    for (int i = 0; i + 1 < (int)u.size(); i++) {
        int x = sf.sa[i], y = sf.sa[i + 1];
        if ((x < n) == (y < n) || sf.lcp[i] <= best) continue;
        best = sf.lcp[i];
        if (x > y) swap(x, y);  // x in s, y in t
        a = x, c = y - n - 1;
    }
    cout << a << ' ' << a + best << ' ' << c << ' ' << c + best << '\n';
}
