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

void solve() {
    int n, m;
    cin >> n >> m;
    vector<int> a(n - 1);
    cin >> a;
    a.insert(a.begin(), 0);
    vector<int> t(n - 1);
    cin >> t;
    t.insert(t.begin(), 0);

    vector<vector<int>> g(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        --u;
        --v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    vector<int> ans(n, INT64_MAX);

    set<pair<int, int>> q;
    q.insert({-1, 0});
    for (int i = 1; i < n; ++i) {
        q.insert({INT64_MAX, i});
    }

    while (!q.empty()) {
        auto [w, v] = *q.begin();
        q.erase(q.begin());

        for (auto u : g[v]) {
            if (u == 0) {
                continue;
            }
            int new_w = max(0ll, (w + 1 - a[u] + t[u] - 1) / t[u]) * t[u] + a[u];
            if (ans[u] > new_w) {
                q.erase({ans[u], u});
                ans[u] = new_w;
                q.insert({ans[u], u});
            }
        }
    }

    ans.erase(ans.begin());
    cout << ans << '\n';
}

int32_t main() {
    start;

    solve();

    finish;
}
