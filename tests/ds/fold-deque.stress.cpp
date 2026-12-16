#include "test-utils.h"
#include "ds/fold-deque.h"

struct MonoidSumLL {
    using T = long long;
    static T e() { return 0; }
    static T op(T a, T b) { return a + b; }
};

struct MonoidConcat {
    using T = string;
    static T e() { return ""; }
    static T op(const T& a, const T& b) { return a + b; }
};

int main() {
    for (long long it = 0; it < test::iters(2000); it++) {
        FoldDeque<MonoidConcat> dq;
        deque<string> ref;
        int ops = test::rand_int(0, 100);
        for (int k = 0; k < ops; k++) {
            int type = test::rand_int(0, 3);
            string x(1, char('a' + test::rand_int(0, 25)));
            if (type == 0) {
                dq.push_back(x), ref.push_back(x);
            } else if (type == 1) {
                dq.push_front(x), ref.push_front(x);
            } else if (type == 2 && !ref.empty()) {
                CHECK_EQ(dq.front(), ref.front());
                dq.pop_front(), ref.pop_front();
            } else if (!ref.empty()) {
                CHECK_EQ(dq.back(), ref.back());
                dq.pop_back(), ref.pop_back();
            }
            string all;
            for (auto& s : ref) all += s;
            CHECK_EQ(dq.fold(), all);
            CHECK_EQ(dq.size(), (int)ref.size());
            CHECK_EQ(dq.empty(), ref.empty());
        }
    }
    // Amortized O(1): alternating pops at both ends must stay fast.
    // (A cheap monoid here: concatenation would store O(n^2) characters in the folds.)
    FoldDeque<MonoidSumLL> big;
    for (int i = 0; i < 200000; i++) big.push_back(1);
    for (int i = 0; i < 100000; i++) {
        big.pop_front();
        big.pop_back();
        big.push_back(2);
        big.push_front(3);
        big.pop_front(), big.pop_back();
    }
    CHECK_EQ(big.size(), 0);
    CHECK_EQ(big.fold(), 0LL);
    test::pass();
}
