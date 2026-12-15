/*
* Prefix Sum in 1D
* Complexity: O(n) build, O(1) query
* Verified: -
*/

// Query a[l..r] using pref[r+1]-pref[l]. a is zero based
vector<ll> pref(n+1);
for(int i=0;i<n;i++){
    pref[i+1]=pref[i]+a[i];
}
