// pb_ds turns on O(n)-per-operation self checks under _GLIBCXX_DEBUG: test without it.
#undef _GLIBCXX_DEBUG
#undef _GLIBCXX_DEBUG_PEDANTIC
#include "test-utils.h"
#include "ds/ordered-set.h"

int main() {
    for (long long it = 0; it < test::iters(2000); it++) {
        OrderedSet<int> s;
        OrderedSet<pair<int, int>> ms;  // multiset
        OrderedMap<int, int, greater<int>> m;
        set<int> rs;
        multiset<int> rms;
        map<int, int, greater<int>> rm;
        int id = 0, v = test::rand_int(1, 30);
        for (int k = 0; k < 60; k++) {
            int x = test::rand_int(-v, v), type = test::rand_int(0, 3);
            if (type == 0) {
                s.insert(x), rs.insert(x);
                ms.insert({x, id++}), rms.insert(x);
                m[x] += k, rm[x] += k;
            } else if (type == 1) {
                s.erase(x), rs.erase(x);
                auto it2 = ms.lower_bound({x, INT_MIN});
                if (it2 != ms.end() && it2->first == x) ms.erase(it2);
                if (rms.count(x)) rms.erase(rms.find(x));
                m.erase(x), rm.erase(x);
            } else {
                CHECK_EQ((int)s.order_of_key(x), (int)distance(rs.begin(), rs.lower_bound(x)));
                CHECK_EQ((int)ms.order_of_key({x, INT_MIN}), (int)distance(rms.begin(), rms.lower_bound(x)));
                CHECK_EQ((int)m.order_of_key(x), (int)distance(rm.begin(), rm.lower_bound(x)));
            }
            CHECK_EQ(s.size(), rs.size());
            CHECK_EQ(ms.size(), rms.size());
            int kk = test::rand_int(0, (int)rs.size());
            if (kk < (int)rs.size()) CHECK_EQ(*s.find_by_order(kk), *next(rs.begin(), kk));
            else CHECK(s.find_by_order(kk) == s.end());
            if (!rms.empty()) {
                int j = test::rand_int(0, (int)rms.size() - 1);
                CHECK_EQ(ms.find_by_order(j)->first, *next(rms.begin(), j));
            }
            if (!rm.empty()) {
                int j = test::rand_int(0, (int)rm.size() - 1);
                CHECK(*m.find_by_order(j) == *next(rm.begin(), j));
            }
        }
    }
    test::pass();
}
