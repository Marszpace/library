// Stand-in for the top of your contest template.
//
// The header check compiles every lib file after this prelude to catch name
// clashes between the library and your template (e.g. a lib file declaring
// `using ll = long long;` while the template has `#define ll long long`).
//
// >>> Replace the block below with the real top section of your template. <<<
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<long long, long long>;
using vi = vector<int>;
using vll = vector<long long>;

#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define sz(x) (int)(x).size()
