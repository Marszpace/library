#include "test-utils.h"
#include "ds/meldable-heap.h"

template <class Cmp>
int best(const multiset<int>& s, Cmp cmp) {
    return cmp(*s.rbegin(), *s.begin()) ? *s.rbegin() : *s.begin();
}

// Non-persistent: heaps are consumed by meld.
template <class Cmp>
void test_plain(Cmp cmp) {
    MeldableHeap<int, Cmp> h(cmp);
    vector<int> roots(3, 0);
    vector<multiset<int>> ref(3);
    for (int k = 0; k < 200; k++) {
        int i = test::rand_int(0, (int)roots.size() - 1), type = test::rand_int(0, 3);
        if (type == 0) {
            int x = test::rand_int(-20, 20);
            roots[i] = h.push(roots[i], x), ref[i].insert(x);
        } else if (type == 1 && !ref[i].empty()) {
            int x = best(ref[i], cmp);
            CHECK_EQ(h.top(roots[i]), x);
            roots[i] = h.pop(roots[i]), ref[i].erase(ref[i].find(x));
        } else if (type == 2 && roots.size() >= 2) {
            int j = test::rand_int(0, (int)roots.size() - 1);
            if (i == j) continue;
            roots[i] = h.meld(roots[i], roots[j]);
            ref[i].insert(ref[j].begin(), ref[j].end());
            roots.erase(roots.begin() + j), ref.erase(ref.begin() + j);
        } else {
            roots.push_back(0), ref.emplace_back();
        }
        for (int j = 0; j < (int)roots.size(); j++) {
            CHECK_EQ(h.size(roots[j]), (int)ref[j].size());
            CHECK_EQ(h.empty(roots[j]), ref[j].empty());
            if (!ref[j].empty()) CHECK_EQ(h.top(roots[j]), best(ref[j], cmp));
        }
    }
}

// Persistent: every version stays valid; drain a random old version at the end.
void test_persistent() {
    MeldableHeap<int, less<int>, true> h;
    vector<int> roots = {0};
    vector<multiset<int>> ref(1);
    for (int k = 0; k < 150; k++) {
        int i = test::rand_int(0, (int)roots.size() - 1), type = test::rand_int(0, 2);
        multiset<int> s = ref[i];
        int r;
        if (type == 0) {
            int x = test::rand_int(-20, 20);
            r = h.push(roots[i], x), s.insert(x);
        } else if (type == 1 && !s.empty()) {
            CHECK_EQ(h.top(roots[i]), *s.begin());
            r = h.pop(roots[i]), s.erase(s.begin());
        } else {
            int j = test::rand_int(0, (int)roots.size() - 1);
            r = h.meld(roots[i], roots[j]), s.insert(ref[j].begin(), ref[j].end());
        }
        roots.push_back(r), ref.push_back(s);
    }
    for (int j = 0; j < (int)roots.size(); j++) {
        CHECK_EQ(h.size(roots[j]), (int)ref[j].size());
        if (!ref[j].empty()) CHECK_EQ(h.top(roots[j]), *ref[j].begin());
    }
    int i = test::rand_int(0, (int)roots.size() - 1), r = roots[i];
    vector<int> drained, expect(ref[i].begin(), ref[i].end());
    while (!h.empty(r)) drained.push_back(h.top(r)), r = h.pop(r);
    CHECK_EQ(drained, expect);
}

int main() {
    for (long long it = 0; it < test::iters(1000); it++) {
        test_plain(less<int>());
        test_plain(greater<int>());
        test_persistent();
    }
    test::pass();
}
