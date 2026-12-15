/*
* Coordinate Compression
* Complexity: O(n) build, O(1) query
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
