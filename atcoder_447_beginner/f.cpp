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

vector<vector<int>> g;
vector<int> biggest_ending;
int ans;

void dfs(int v, int p) {
    bool not_is_root = p != -1;
    int children = 0;
    pair<int, int> biggest{0, -1};
    pair<int, int> second_biggest{0, -1};
    for (auto u : g[v]) {
        if (u == p) {
            continue;
        }
        dfs(u, v);
        ++children;
        if (biggest_ending[u] >= biggest.first) {
            second_biggest = biggest;
            biggest.first = biggest_ending[u];
            biggest.second = u;
        } else if (biggest_ending[u] >= second_biggest.first) {
            second_biggest.first = biggest_ending[u];
            second_biggest.second = u;
        }
    }
    int current_biggest = 0;
    if (children == 1) {
        if (not_is_root) {
            current_biggest = 1;
        }
    } else if (children == 2) {
        biggest_ending[v] = 1;
        current_biggest = 1;
        if (not_is_root) {
            current_biggest = max(current_biggest, biggest.first + 1);
        }
    } else if (children >= 3) {
        biggest_ending[v] = biggest.first + 1;
        current_biggest = biggest_ending[v];
    }

    if (ssize(g[v]) - 2 >= 2) {
        current_biggest = max(current_biggest, biggest.first + second_biggest.first + 1);
    }

    ans = max(ans, current_biggest);
}

void solve() {
    int n;
    cin >> n;
    g.assign(n, vector<int>());
    biggest_ending.assign(n, 0);
    ans = 0;
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        --u;
        --v;
        g[u].push_back(v);
        g[v].push_back(u);
    }

    dfs(0, -1);

    cout << ans << '\n';
}

int32_t main() {
    start;

    int t;
    cin >> t;
    while (t--) {
        solve();
    }

    finish;
}
