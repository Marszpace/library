/*
* Prefix Sums in 1D
*
* Usage:
*   Needs a (vector<ll>, 0-based) and n in scope.
*   Sum of a[l..r] = pref[r+1] - pref[l]
* Complexity: O(n) build, O(1) query
* Requires: ll
* Verified: -
*/

// Query a[l..r] using pref[r+1]-pref[l]. a is zero based
vector<ll> pref(n+1);
for(int i=0;i<n;i++){
    pref[i+1]=pref[i]+a[i];
}
