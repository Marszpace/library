/*
* Difference Array in 1D
*
* Many range-add updates on an array, then rebuild it once.
*
* Usage:
*   Needs a (vector<ll>, 0-based) and n in scope.
*   Add v to a[l..r]:  diff[l] += v;  diff[r+1] -= v;
*   After all updates, the rebuild loop writes the final array into newa.
* Complexity: O(n) build, O(1) per update, O(n) rebuild
* Requires: ll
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

