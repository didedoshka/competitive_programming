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

constexpr int M = 998244353;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    cin >> a;

    map<int, vector<int>> m;

    map<int, vector<int>> dp;

    for (int i = 0; i < n; ++i) {
        int v = a[i];
        m[v].push_back(i);
    }
    for (auto [k, v] : m) {
        if (v.size() >= k) {
            dp[k] = vector<int>(n + 1);
        }
    }

    dp[0] = vector<int>(n + 1);
    dp[0][0] = 1;

    m.clear();

    int l = 0;
    for (int i = 0; i < n; ++i) {
        int v = a[i];
        if (i != 0 && a[i] != a[i - 1]) {
            l = i;
        }
        m[v].push_back(i);
        for (const auto &p : dp) {
            dp[p.first][i + 1] = dp[p.first][l];
        }
        if (m[v].size() < v) {
            continue;
        }
        int j = m[v][m[v].size() - v];
        dp[v][i + 1] = (dp[v][i + 1] + (dp[0][j] - dp[v][j] + M) % M) % M;
        dp[0][i + 1] = (dp[0][i + 1] + (dp[0][j] - dp[v][j] + M) % M) % M;
    }

    cout << "a " << a << '\n';
    for (auto &[k, v] : dp) {
        cout << k << '\n';
        cout << v << '\n';
    }
    // cout << dp[0] << '\n';
    cout << dp[0][n] << '\n';
}

int32_t main() {
    start;

    solve();

    finish;
}
