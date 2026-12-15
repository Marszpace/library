/*
* Solves ax+by=gcd(a,b)
* Complexity: O(log(min(a,b))
* Verified: -
*/

// Returns {gcd,x,y} where ax+by=gcd(a,b)
tuple<ll,ll,ll> euclid(ll a, ll b) {
	if (b==0) {
        return {a,1,0};
    }
    auto [d,x1,y1]=gcd(b,a%b);
	return {d, y1, x1-y1*(a/b)};
}
