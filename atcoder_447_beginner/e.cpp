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

constexpr int maxn = 3e5 + 5;
int p[maxn], s[maxn];
int cnt;

int leader(int v) {
    return (p[v] == v) ? v : p[v] = leader(p[v]);
}

void unite(int a, int b) {
    a = leader(a), b = leader(b);
    if (a != b) {
        --cnt;
    }
    if (s[a] > s[b]) {
        swap(a, b);
    }
    s[b] += s[a];
    p[a] = b;
}

void init(int n) {
    for (int i = 0; i < n; i++) {
        p[i] = i, s[i] = 1;
    }
    cnt = n;
}

constexpr int M = 998244353;
int binpow(int a, int p) {
    if (p == 0) {
        return 1;
    }
    if (p % 2 == 0) {
        int b = binpow(a, p / 2);
        return b * b % M;
    } else {
        return binpow(a, p - 1) * a % M;
    }
}

void solve() {
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> edges(m);
    for (int i = 0; i < m; ++i) {
        cin >> edges[i].first >> edges[i].second;
        --edges[i].first;
        --edges[i].second;
    }

    init(n);
    int ans = 0;
    for (int i = m - 1; i >= 0; --i) {
        if (cnt == 2) {
            int u = leader(edges[i].first);
            int v = leader(edges[i].second);
            if (u != v) {
                ans = (ans + binpow(2, i + 1)) % M;
            } else {
                unite(u, v);
            }
        } else {
            unite(edges[i].first, edges[i].second);
        }
    }

    cout << ans << '\n';
}

int32_t main() {
    start;

    solve();

    finish;
}
