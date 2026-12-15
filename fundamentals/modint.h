/*
* Modular Integer (Mint)
*
* Usage:
*   mint x = 5, y = 3;          // MOD = 998244353
*   x + y, x - y, x * y, x / y, -x, ++x, x == y
*   x.pow(k), x.inv(), cin >> x, cout << x
*   Other modulus: Mint<1000000007>
* Complexity: + - * O(1); / and inv() O(log MOD); pow(k) O(log k)
* Notes: inv() uses Fermat's little theorem, so MOD must be prime.
* Verified: -
*/

// Modular Arithmetic Template
template <long long MOD = 998244353> //1000000007
struct Mint {
    long long val;

    Mint() : val(0) {}
    Mint(long long v) {
        val = v%MOD;
        while(val<0){val+=MOD;}
    }

    Mint operator-() const {return Mint(-val);}
    Mint& operator++(){val = (val == MOD-1?0:val+1); return *this;}
    Mint& operator--(){val = (val == 0?MOD-1:val-1); return *this;}
    Mint operator++(int){Mint temp = *this; ++*this; return temp;}
    Mint operator--(int){Mint temp = *this; --*this; return temp;}

    Mint& operator+=(const Mint& other){
        val+=other.val;
        if(val>=MOD){val-=MOD;}
        return *this;
    }
    Mint& operator-=(const Mint& other) {
        val-=other.val;
        if(val<0){val+=MOD;}
        return *this;
    }
    Mint& operator*=(const Mint& other) {
        val=(val*other.val)%MOD;
        return *this;
    }

    Mint pow(long long p) const {
        Mint base=*this,res=1;
        while(p>0) {
            if(p&1){res*=base;}
            base*=base;
            p>>=1;
        }
        return res;
    }
    Mint inv() const {
        return pow(MOD-2);
    }
    Mint& operator/=(const Mint& other) {
        return *this *= other.inv();
    }

    friend Mint operator+(Mint lhs, const Mint& rhs){return lhs+=rhs;}
    friend Mint operator-(Mint lhs, const Mint& rhs){return lhs-=rhs;}
    friend Mint operator*(Mint lhs, const Mint& rhs){return lhs*=rhs;}
    friend Mint operator/(Mint lhs, const Mint& rhs){return lhs/=rhs;}

    bool operator==(const Mint& other) const {return val==other.val;}
    bool operator!=(const Mint& other) const {return val!=other.val;}

    friend std::ostream& operator<<(std::ostream& os, const Mint& m){
        return os<<m.val;
    }
    friend std::istream& operator>>(std::istream& is, Mint& m){
        long long v;
        is>>v;
        m=Mint(v);
        return is;
    }
};
using mint = Mint<998244353>;
