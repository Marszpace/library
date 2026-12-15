/*
* Difference Arrays in 1D
* Complexity: O(n) build, O(1) query
* Verified: -
*/

// Add a[l..r] diff[l]+=v, diff[r+1]-=v. a is zero-based
vector<ll> diff(n+1, a[0]);
for(int i=1;i<n;i++){
    diff[i]=a[i]-a[i-1];
}
// Updates
vector<ll> newa(n);
ll cur=0;
for(int i=0;i<n;i++){
    cur+=diff[i];
    newa[i]=cur;
}

