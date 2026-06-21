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

vector<set<pair<i32, i32>>> g;
vector<string> input;

vector<i32> euler_way;

void euler(i32 v, i32 in) {
    while (!g[v].empty()) {
        auto [u, out] = *g[v].begin();
        g[v].erase({u, out});
        euler(u, out);
    }
    euler_way.push_back(in);
}

void solve() {
    i32 n;
    cin >> n;
    input.resize(2 * n);
    g.resize(52);

    vector<vector<i32>> ob(26);
    // vector<vector<i32>> oe(26);
    vector<vector<i32>> yb(26);
    vector<vector<i32>> ye(26);

    for (int i = 0; i < n; ++i) {
        cin >> input[i];
        ob[input[i][0] - 'a'].push_back(i);
        // oe[input[i].back() - 'a'].push_back(i);
    }

    for (int i = n; i < 2 * n; ++i) {
        cin >> input[i];
        yb[input[i][0] - 'a'].push_back(i);
        ye[input[i].back() - 'a'].push_back(i);
    }

    for (int i = 0; i < 26; ++i) {
        for (auto v : ob[i]) {
            g[i].insert({input[v].back() - 'a' + 26, v});
        }
        for (auto v : yb[i]) {
            g[i + 26].insert({input[v].back() - 'a', v});
        }
    }

    bool called = false;

    for (int i = 0; i < 26; ++i) {
        if (ob[i].size() - ye[i].size() == 1) {
            euler(i, 2 * n);
            called = true;
            break;
        }
    }

    if (!called) {
        for (int i = 0; i < 26; ++i) {
            if (!ob[i].empty()) {
                euler(i, 2 * n);
                called = true;
                break;
            }
        }
    }

    euler_way.pop_back();
    reverse(euler_way.begin(), euler_way.end());

    for (auto v : euler_way) {
        cout << input[v] << '\n';
    }
}

i32 main() {
    start;

    solve();

    finish;
}
