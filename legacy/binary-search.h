/*
* Binary Search on Answer
*
* Finds the smallest x in [lo, hi] with func(x) == true.
* func must be monotone over the range: false ... false true ... true.
*
* Usage:
*   Set lo / hi to the search range and fill in func.
*   After the loop: ans = smallest x with func(x) true, or -1 if none.
*   For the largest x with func(x) true (true ... true false ... false),
*   swap the branches: true -> lo = mid+1, ans = mid; false -> hi = mid-1.
* Complexity: O(log(hi - lo)) calls to func
* Requires: ll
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

