#include <algorithm>
#include <bitset>
#include <cassert>
#include <cmath>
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
    int START = clock()
#define finish                                                                  \
    cout << "\ntime: " << (clock() - START) / (double)(CLOCKS_PER_SEC) << '\n'; \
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

map<int, vector<i32>> good;
vector<i32> cur;

void gen_arr(i32 k, i32 s) {
    if (s > 1000) {
        return;
    }
    good[s] = cur;
    cur.push_back(k + 1);
    gen_arr(k + 1, s + k + 1);
    cur.pop_back();

    cur.push_back(2 * k);
    gen_arr(2 * k, s + 2 * k);
    cur.pop_back();
}


void solve() {
    cur.push_back(1);
    gen_arr(1, 1);
    i32 n;
    cin >> n;

    // for (auto [s, arr] : good) {
    //     cout << s << '\n';
    //     cout << arr << '\n';
    // }

    if (good.count(n)) {
        cout << good[n] << '\n';
    } else {
        cout << -1 << '\n';
    }
}

i32 main() {
    start;

    solve();

    finish;
}
