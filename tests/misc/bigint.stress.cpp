#include "test-utils.h"
#include "misc/bigint.h"

using ll = long long;
using i128 = __int128;

string show128(i128 x) {
    if (x == 0) return "0";
    bool neg = x < 0;
    string s;
    unsigned __int128 u = neg ? 0 - (unsigned __int128)x : (unsigned __int128)x;
    for (; u > 0; u /= 10) s += char('0' + int(u % 10));
    if (neg) s += '-';
    reverse(s.begin(), s.end());
    return s;
}

string rand_digits(int len) {
    string s;
    for (int i = 0; i < len; i++) s += char('0' + test::rand_int(i == 0 ? 1 : 0, 9));
    return s.empty() ? "0" : s;
}

// brute: decimal schoolbook on magnitudes
string mul_brute(const string& a, const string& b) {
    if (a == "0" || b == "0") return "0";
    vector<int> r(a.size() + b.size());
    for (int i = (int)a.size() - 1; i >= 0; i--)
        for (int j = (int)b.size() - 1; j >= 0; j--) r[i + j + 1] += (a[i] - '0') * (b[j] - '0');
    for (int k = (int)r.size() - 1; k > 0; k--) r[k - 1] += r[k] / 10, r[k] %= 10;
    string s;
    for (int x : r)
        if (!s.empty() || x != 0) s += char('0' + x);
    return s;
}

int main() {
    // small values against __int128
    for (ll it = 0; it < test::iters(200000); it++) {
        ll lim = it % 3 == 0 ? 20 : it % 3 == 1 ? 2000000000LL : LLONG_MAX;
        ll x = test::rand_int(-lim, lim), y = test::rand_int(-lim, lim);
        if (it % 50 == 0) x = LLONG_MIN;
        BigInt a = x, b(to_string(y));
        CHECK_EQ(a.to_string(), to_string(x));
        CHECK_EQ((a + b).to_string(), show128((i128)x + y));
        CHECK_EQ((a - b).to_string(), show128((i128)x - y));
        CHECK_EQ((a * b).to_string(), show128((i128)x * y));
        CHECK_EQ(a < b, x < y);
        CHECK_EQ(a == b, x == y);
        CHECK_EQ(a >= b, x >= y);
        CHECK_EQ((-a).to_string(), show128(-(i128)x));
        ll d = test::rand_int(1LL, it % 2 ? 10LL : 4294967295LL) * (test::rand_int(0, 1) ? 1 : -1);
        CHECK_EQ((a / d).to_string(), show128((i128)x / d));
        CHECK_EQ(a % d, (ll)((i128)x % d));
    }
    // parsing: signs, leading zeros, -0
    CHECK_EQ(BigInt("-0").to_string(), string("0"));
    CHECK_EQ(BigInt("+000123").to_string(), string("123"));
    CHECK_EQ(BigInt("-0000000000000000000001").to_string(), string("-1"));
    CHECK(BigInt("-0") == BigInt(0));
    CHECK(!(-BigInt(0)).neg);
    CHECK_EQ((BigInt(5) - BigInt(5)).to_string(), string("0"));
    CHECK(!(BigInt(-3) * BigInt(0)).neg);
    // limb sums of exactly 1e9 and borrows across many limbs
    CHECK_EQ((BigInt(999999999) + BigInt(1)).to_string(), string("1000000000"));
    CHECK_EQ((BigInt(500000000) + BigInt(500000000)).to_string(), string("1000000000"));
    CHECK_EQ((BigInt(string(50, '9')) + BigInt(1)).to_string(), "1" + string(50, '0'));
    CHECK_EQ((BigInt("1" + string(50, '0')) - BigInt(1)).to_string(), string(50, '9'));
    CHECK_EQ((BigInt("-1" + string(50, '0')) + BigInt(1)).to_string(), "-" + string(50, '9'));
    // large numbers: schoolbook brute, identities, both multiplication paths
    for (ll it = 0; it < test::iters(300); it++) {
        int la = test::rand_int(0, it % 3 == 0 ? 40 : 2500), lb = test::rand_int(0, it % 2 ? 300 : 2500);
        string sa = rand_digits(la), sb = rand_digits(lb);
        if (it % 7 == 0) sa = string(la + 1, '9'), sb = string(lb + 1, '9');  // all carries
        bool na = test::rand_int(0, 1) && sa != "0", nb = test::rand_int(0, 1) && sb != "0";
        BigInt a((na ? "-" : "") + sa), b((nb ? "-" : "") + sb);
        string prod = mul_brute(sa, sb);
        if (prod != "0" && na != nb) prod = "-" + prod;
        CHECK_EQ((a * b).to_string(), prod);
        CHECK((a + b) - b == a);
        CHECK((a - b) + b == a);
        CHECK(a + b == b + a);
        CHECK_EQ(a < b, b > a);
        ll d = test::rand_int(1LL, 4294967295LL);
        auto [q, r] = a.divmod(d);
        CHECK(q * BigInt(d) + BigInt(r) == a);
        CHECK(r > -d && r < d && (r == 0 || (r < 0) == a.neg));
    }
    // a huge product: (10^k - 1)^2 = 10^2k - 2 * 10^k + 1
    {
        int k = 300000;
        BigInt x(string(k, '9'));
        string want = string(k - 1, '9') + "8" + string(k - 1, '0') + "1";
        CHECK_EQ((x * x).to_string(), want);
    }
    stringstream ss("-12345678901234567890 7");
    BigInt u, v;
    ss >> u >> v;
    ostringstream os;
    os << u * v;
    CHECK_EQ(os.str(), string("-86419752308641975230"));
    test::pass();
}
