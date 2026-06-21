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
using f32 = float;
using f64 = double;
using f80 = long double;

#define int i64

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

vector<vector<i64>> g;
vector<array<i64, 3>> can;

void dfs(i64 v, i64 p) {
    for (auto u : g[v]) {
        if (u == p) {
            continue;
        }
        dfs(u, v);
    }
    array<i64, 3> prev_can = {1, 0, 0};
    for (auto u : g[v]) {
        if (u == p) {
            continue;
        }
        can[v].fill(0);
        for (i64 i = 0; i < 3; ++i) {
            if (can[u][i]) {
                for (i64 j = 0; j < 3; ++j) {
                    if (prev_can[j]) {
                        can[v][(i + j) % 3] = 1;
                    }
                }
            }
        }
        prev_can = can[v];
    }

    can[v][1] = 1;
}

void solve() {
    i64 n;
    cin >> n;
    g.assign(n, vector<i64>());
    can.assign(n, array<i64, 3>());
    for (i64 i = 0; i < n; ++i) {
        can[i].fill(0);
    }
    for (i64 i = 0; i < n - 1; ++i) {
        i64 u, v;
        cin >> u >> v;
        u--;
        v--;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    dfs(0, -1);
    if (can[0][0]) {
        cout << "yes";
    } else {
        cout << "no";
    }
    cout << '\n';
}

i32 main() {
    start;

    i64 t;
    cin >> t;
    while (t--) {
        solve();
    }

    finish;
}
