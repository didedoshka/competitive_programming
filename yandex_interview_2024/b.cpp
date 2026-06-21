#include <algorithm>
#include <bitset>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <ctime>
#include <iostream>
#include <map>
#include <numbers>
#include <numeric>
#include <queue>
#include <random>
#include <set>
#include <stack>
#include <vector>

#ifdef DDD
#define start              \
    cout.setf(ios::fixed); \
    cout.precision(10);    \
    i32 START = clock()
#define finish                                                               \
    cout << "\ntime: " << (clock() - START) / (d80)(CLOCKS_PER_SEC) << '\n'; \
    return 0
#else
#define start                         \
    cin.tie(NULL);                    \
    cout.tie(NULL);                   \
    ios_base::sync_with_stdio(false); \
    cout.setf(ios::fixed);            \
    cout.precision(10)
#define finish return 0
#endif

using namespace std;

using i32 = int32_t;
using i64 = int64_t;
using u32 = uint32_t;
using u64 = uint64_t;
using d80 = long double;

// vector input
template <typename T>
istream &operator>>(istream &is, vector<T> &vec) {
    for (auto &i : vec) {
        is >> i;
    }
    return is;
}

// vector output
template <typename T>
ostream &operator<<(ostream &os, vector<T> &vec) {
    for (T i : vec) {
        os << i << ' ';
    }
    return os;
}

const i32 A = 26;

struct node {
    i32 to[A];
    i32 pop;
    i32 best;
};

i32 last = 0;

const i32 N = 2000001;

node trie[N];

void trie_insert(string b, i32 ind, i32 pop) {
    i32 cur = 0;

    for (i32 i = 0; i < b.size(); ++i) {
        if (trie[cur].to[b[i] - 'a'] == 0) {
            trie[cur].to[b[i] - 'a'] = ++last;
            trie[last].pop = -1;
            trie[last].best = -1;
        }
        cur = trie[cur].to[b[i] - 'a'];
    }

    trie[cur].pop = pop;
    trie[cur].best = ind;
}

void trie_resolve(i32 cur) {
    for (i32 i = 0; i < A; ++i) {
        if (trie[cur].to[i] != 0) {
            trie_resolve(trie[cur].to[i]);
            if (trie[cur].pop < trie[trie[cur].to[i]].pop) {
                trie[cur].pop = trie[trie[cur].to[i]].pop;
                trie[cur].best = trie[trie[cur].to[i]].best;
            }
        }
    }
}

i32 q;
i32 cur_q;

void trie_find(i32 cur) {
    while (true) {
        if (cur_q == q) {
            return;
        }
        if (cur_q == 0 && cur == 0) {
        } else {
            cout << trie[cur].best << '\n';
            cur_q += 1;
        }
        if (cur_q == q) {
            return;
        }

        char t;
        cin >> t;
        if (t == '-') {
            return;
        }
        char ch;
        cin >> ch;
        if (trie[cur].to[ch - 'a'] == 0) {
            trie[cur].to[ch - 'a'] = ++last;
            trie[last].pop = -1;
            trie[last].best = -1;
        }
        trie_find(trie[cur].to[ch - 'a']);
    }
}

void solve() {
    i32 n;
    cin >> n >> q;

    for (i32 i = 0; i < n; ++i) {
        string b;
        i32 pop;
        cin >> b >> pop;
        trie_insert(b, i + 1, pop);
    }

    trie_resolve(0);

    trie_find(0);
}

i32 main() {
    start;

    solve();

    finish;
}
