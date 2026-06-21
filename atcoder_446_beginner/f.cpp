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

int leader(int v) {
    return (p[v] == v) ? v : p[v] = leader(p[v]);
}

void unite(int a, int b) {
    a = leader(a), b = leader(b);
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
}

vector<vector<int>> in_smaller;
vector<vector<int>> out;
vector<bool> reachable;

// set<int> unreachable;
set<int> bad;

int reachable_amount;

void add_to_reachable(int v, int k) {
    reachable[v] = true;
    ++reachable_amount;
    for (auto u : out[v]) {
        if (u > k) {
            bad.insert(u);
        } else {
            if (!reachable[u]) {
                add_to_reachable(u, k);
            }
        }
    }
}

void solve() {
    int n, m;
    cin >> n >> m;
    in_smaller.resize(n);
    out.resize(n);

    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        --u;
        --v;

        if (u < v) {
            in_smaller[v].push_back(u);
        }
        out[u].push_back(v);
    }

    init(n);

    reachable.assign(n, false);
    add_to_reachable(0, 0);

    for (int k = 0; k < n; ++k) {
        bad.erase(k);
        for (auto u : in_smaller[k]) {
            if (reachable[u]) {
                add_to_reachable(k, k);
                break;
            }
        }

        if (reachable_amount == k + 1) {
            cout << bad.size() << '\n';
        } else {
            cout << -1 << '\n';
        }
    }
}

int32_t main() {
    start;

    solve();

    finish;
}
