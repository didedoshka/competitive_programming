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
#define cerr \
    if (0)   \
    cerr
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
    int n, m, k;
    cin >> n >> m >> k;
    vector<vector<pair<int, int>>> g(n);
    vector<int> s(k);
    for (int i = 0; i < k; ++i) {
        cin >> s[i];
        --s[i];
    }
    for (int i = 0; i < m; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        --u;
        --v;
        g[u].emplace_back(v, w);
        g[v].emplace_back(u, w);
    }

    vector<int> d(n, INT64_MAX);
    vector<int> st(n, -1);
    set<tuple<int, int, int>> q;
    for (int i = 0; i < k; ++i) {
        d[s[i]] = 0;
        st[s[i]] = s[i];
        q.insert({0, s[i], s[i]});
    }
    while (!q.empty()) {
        auto [dv, v, stv] = *q.begin();
        q.erase(q.begin());
        for (auto [u, w] : g[v]) {
            if (d[u] > dv + w || (d[u] == dv + w && st[u] > st[v])) {
                q.erase({d[u], u, st[u]});
                d[u] = dv + w;
                st[u] = stv;
                q.insert({d[u], u, st[v]});
            }
        }
    }
    vector<vector<int>> st_by(n);
    for (int i = 0; i < n; ++i) {
        st_by[st[i]].push_back(i);
    }
    int max = 0;
    int maxi = 0;
    for (int i = 0; i < n; ++i) {
        if (st_by[i].size() > max) {
            max = st_by[i].size();
            maxi = i;
        }
        cerr << i << '\n';
        cerr << st_by[i] << '\n';
    }
    int max2 = max;
    int maxi2 = maxi;

    vector<int> d2 = d;
    vector<int> st2 = st;
    vector<int> st_diff(n);
    for (auto cur : s) {
        cerr << cur << '\n';
        for (auto v : st_by[cur]) {
            d2[v] = INT64_MAX;
        }

        if (cur == maxi) {
            max = 0;
            maxi = 0;
            for (int i = 0; i < n; ++i) {
                if (i == cur) {
                    continue;
                }
                if (st_by[i].size() > max) {
                    max = st_by[i].size();
                    maxi = i;
                }
            }
        }

        for (auto v : st_by[cur]) {
            int best_u = -1;
            int best_d2 = INT64_MAX;
            for (auto [u, w] : g[v]) {
                if (d2[u] != INT64_MAX && (d2[u] + w < best_d2 || (d2[u] + w == best_d2 && st2[u] < st2[v]))) {
                    best_d2 = d2[u] + w;
                    best_u = u;
                }
            }
            if (best_u != -1) {
                d2[v] = best_d2;
                st2[v] = st2[best_u];
                q.insert({d2[v], v, st2[v]});
            }
        }

        while (!q.empty()) {
            auto [dv, v, stv] = *q.begin();
            cerr << dv << ' ' << v << ' ' << stv << '\n';
            q.erase(q.begin());
            for (auto [u, w] : g[v]) {
                if (d2[u] > dv + w || (d2[u] == dv + w && st2[u] > st2[v])) {
                    q.erase({d2[u], u, st2[u]});
                    d2[u] = dv + w;
                    st2[u] = stv;
                    q.insert({d2[u], u, st2[v]});
                }
            }
        }
        int cur_max = max;
        for (auto v : st_by[cur]) {
            ++st_diff[st2[v]];
            if (st_by[st2[v]].size() + st_diff[st2[v]] > cur_max) {
                cur_max = st_by[st2[v]].size() + st_diff[st2[v]];
            }
        }
        cerr << "st: " << st_diff << '\n';
        for (auto v : st_by[cur]) {
            --st_diff[st2[v]];
        }

        cerr << "ans: ";
        cout << cur_max << ' ';
        cerr << '\n';

        for (auto v : st_by[cur]) {
            d2[v] = d[v];
            st2[v] = st[v];
        }

        max = max2;
        maxi = maxi2;
    }
}

int32_t main() {
    start;

    solve();

    finish;
}
