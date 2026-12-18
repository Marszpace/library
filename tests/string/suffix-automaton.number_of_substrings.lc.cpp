// problem: https://judge.yosupo.jp/problem/number_of_substrings
#include <bits/stdc++.h>
using namespace std;
#include "string/suffix-automaton.h"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    cout << SuffixAutomaton<26, 'a'>(s).distinct_substrings() << '\n';
}
