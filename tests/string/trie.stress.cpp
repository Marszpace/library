#include "test-utils.h"
#include "string/trie.h"

string rand_word(int maxlen) {
    string w(test::rand_int(0, maxlen), 'a');
    for (char& c : w) c = char('a' + test::rand_int(0, 2));
    return w;
}

int main() {
    for (long long it = 0; it < test::iters(300); it++) {
        Trie<3, 'a'> tr;
        multiset<string> ref;
        for (int q = 0; q < 200; q++) {
            int op = test::rand_int(0, 4);
            string w = rand_word(4);
            if (op == 0) {
                int c = test::rand_int(1, 2);
                tr.insert(w, c);
                for (int k = 0; k < c; k++) ref.insert(w);
            } else if (op == 1 && ref.count(w)) {
                tr.erase(w), ref.erase(ref.find(w));
            } else if (op == 2) {
                CHECK_EQ(tr.count(w), (int)ref.count(w));
                int pre = 0;
                for (auto& x : ref) pre += x.compare(0, w.size(), w) == 0;
                CHECK_EQ(tr.count_prefix(w), pre);
            } else if (op == 3 && !ref.empty()) {
                int k = test::rand_int(0, (int)ref.size() - 1);
                CHECK_EQ(tr.kth(k), *next(ref.begin(), k));
            }
            CHECK_EQ(tr.size(), (int)ref.size());
        }
        CHECK_EQ(tr.count("d"), 0);  // outside the alphabet
    }
    test::pass();
}
