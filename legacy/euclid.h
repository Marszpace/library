/*
* Extended Euclidean Algorithm
*
* Solves a*x + b*y = gcd(a, b).
*
* Usage:
*   auto [g, x, y] = euclid(a, b);
*   Inverse of a mod m (only when g == 1):  (x % m + m) % m
* Complexity: O(log(min(a, b)))
* Requires: ll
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
