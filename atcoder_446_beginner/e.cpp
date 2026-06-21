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

#define int long long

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

int m;
int pair_to_int(int a, int b) {
    return a * m + b;
}

vector<vector<int>> g;
vector<int> result;

int ans;

void dfs(int v) {
    result[v] = 1;
    ans += 1;

    for (auto u : g[v]) {
        if (result[u] == 0) {
            dfs(u);
        }
    }
}

void solve() {
    int a, b;
    cin >> m >> a >> b;

    g.resize(m * m);
    result.assign(m * m, 0);

    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < m; ++j) {
            // cout << i << ' ' << j << '\n';
            // cout << j << ' ' << (a * j + b * i) % m << '\n' << '\n';;
            g[pair_to_int(j, (a * j + b * i) % m)].push_back(pair_to_int(i, j));
        }
    }

    for (int i = 0; i < m; ++i) {
        int v = pair_to_int(0, i);
        if (result[v] == 0) {
            dfs(v);
        }

        v = pair_to_int(i, 0);
        if (result[v] == 0) {
            dfs(v);
        }
    }

    cout << m * m - ans << '\n';
}

int32_t main() {
    start;

    solve();

    finish;
}
