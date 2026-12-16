#include "test-utils.h"
#include "ds/binary-trie.h"

template <int BITS>
void run() {
    BinaryTrie<BITS> tr;
    multiset<long long> ref;
    long long lim = 1LL << BITS, vmax = test::rand_int(0, 1) ? min(lim - 1, 20LL) : lim - 1;
    auto rv = [&] { return test::rand_int(0LL, vmax); };
    for (int k = 0; k < 80; k++) {
        int type = test::rand_int(0, 4);
        long long x = rv();
        if (type == 0) {
            int c = test::rand_int(1, 2);
            tr.insert(x, c);
            for (int i = 0; i < c; i++) ref.insert(x);
        } else if (type == 1 && !ref.empty()) {
            long long y = *next(ref.begin(), test::rand_int(0, (int)ref.size() - 1));
            tr.erase(y), ref.erase(ref.find(y));
        } else if (!ref.empty()) {
            long long mask = rv();
            vector<long long> xs;
            for (long long y : ref) xs.push_back(y ^ mask);
            sort(xs.begin(), xs.end());
            int kk = test::rand_int(0, (int)xs.size() - 1);
            CHECK_EQ(tr.kth(kk, mask), xs[kk]);
            CHECK_EQ(tr.min_xor(mask), xs.front());
            CHECK_EQ(tr.max_xor(mask), xs.back());
            long long q = test::rand_int(-1LL, lim);
            CHECK_EQ(tr.count_less(q, mask), int(lower_bound(xs.begin(), xs.end(), q) - xs.begin()));
        }
        CHECK_EQ(tr.size(), (int)ref.size());
        CHECK_EQ(tr.count(x), (int)ref.count(x));
    }
    CHECK_EQ(tr.count(-1), 0);
    CHECK_EQ(tr.count(lim), 0);
}

int main() {
    for (long long it = 0; it < test::iters(2000); it++) {
        run<1>();
        run<5>();
        run<30>();
        run<62>();
    }
    test::pass();
}
