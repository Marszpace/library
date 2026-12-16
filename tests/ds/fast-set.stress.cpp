#include "test-utils.h"
#include "ds/fast-set.h"

int main() {
    for (long long it = 0; it < test::iters(1000); it++) {
        int choice = test::rand_int(0, 3);
        int n = choice == 0 ? test::rand_int(0, 3) : choice == 1 ? test::rand_int(60, 70) : test::rand_int(1, 300000);
        FastSet fs(n);
        set<int> ref;
        auto rand_i = [&] { return test::rand_int(0, n - 1); };
        int ops = n == 0 ? 0 : 200;
        for (int k = 0; k < ops; k++) {
            int type = test::rand_int(0, 3);
            // Dense around a random centre so neighbouring words and levels interact.
            int i = ref.empty() || test::rand_int(0, 1)
                        ? rand_i()
                        : clamp(*ref.begin() + test::rand_int(-70, 70), 0, n - 1);
            if (type == 0) fs.insert(i), ref.insert(i);
            else if (type == 1) fs.erase(i), ref.erase(i);
            CHECK_EQ(fs.contains(i), ref.count(i) > 0);
            int q = test::rand_int(-2, n + 1);
            auto nx = ref.lower_bound(q);
            CHECK_EQ(fs.next(q), nx == ref.end() ? -1 : *nx);
            auto pv = ref.upper_bound(q);
            CHECK_EQ(fs.prev(q), pv == ref.begin() ? -1 : *std::prev(pv));
        }
        if (n <= 300) {
            for (int q = -1; q <= n; q++) {
                auto nx = ref.lower_bound(q);
                CHECK_EQ(fs.next(q), nx == ref.end() ? -1 : *nx);
                auto pv = ref.upper_bound(q);
                CHECK_EQ(fs.prev(q), pv == ref.begin() ? -1 : *std::prev(pv));
            }
        }
    }
    FastSet empty(0);
    CHECK_EQ(empty.next(0), -1);
    CHECK_EQ(empty.prev(5), -1);
    test::pass();
}
