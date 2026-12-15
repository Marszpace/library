/*
* Coordinate Compression
*
* Maps each a[i] to its 0-based rank among the sorted values of a.
*
* Usage:
*   Needs a (vector<ll>) and n in scope.
*   b[i] = rank of a[i];  coor[b[i]] == a[i] recovers the original value.
*   For dense ranks 0..k-1 (no gaps from duplicates), add after the sort:
*     coor.erase(unique(coor.begin(), coor.end()), coor.end());
* Complexity: O(n log n)
* Requires: ll
* Verified: -
*/

// Compresses a into b
vector<ll> coor = a;
vector<int> b;
sort(coor.begin(),coor.end());

for(int i=0;i<n;i++) {
    b.push_back(
        lower_bound(coor.begin(),coor.end(),a[i])-coor.begin();
    );
}
