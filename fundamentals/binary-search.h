/*
* Binary Search on Function (answer/value)
* Complexity: O(n) build, O(1) query
* Verified: -
*/

// Binary search for max
auto func=[&] (ll x) -> bool {
    return x;
};

ll lo=0, hi=1e9, ans=-1;
while(lo<=hi){
    ll mid=lo+(hi-lo)/2ll;
    if(func(mid)){
        hi=mid-1;
        ans=mid;
    }
    else{
        lo=mid+1;
    }
}

