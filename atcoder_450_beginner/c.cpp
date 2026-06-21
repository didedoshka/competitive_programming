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

int h, w;
vector<vector<bool>> m;

vector<pair<int, int>> d = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

vector<vector<int>> v;

void poison(int y, int x) {
    m[y][x] = false;
    for (auto [dy, dx] : d) {
        int uy = y + dy;
        int ux = x + dx;
        if (!(0 <= uy && uy < h && 0 <= ux && ux < w)) {
            continue;
        }
        if (!m[uy][ux]) {
            continue;
        }
        poison(uy, ux);
    }
}

void dfs(int y, int x, int n) {
    v[y][x] = n;
    for (auto [dy, dx] : d) {
        int uy = y + dy;
        int ux = x + dx;
        if (!(0 <= uy && uy < h && 0 <= ux && ux < w)) {
            continue;
        }
        if (!m[uy][ux]) {
            continue;
        }
        if (v[uy][ux]) {
            continue;
        }
        dfs(uy, ux, n);
    }
}

void solve() {
    cin >> h >> w;
    m.assign(h, vector<bool>(w));
    vector<pair<int, int>> bad;
    for (int i = 0; i < h; ++i) {
        string s;
        cin >> s;
        for (int j = 0; j < w; ++j) {
            if (s[j] == '.') {
                m[i][j] = true;
            }
        }
    }

    for (int i = 0; i < h; ++i) {
        if (m[i][0]) {
            poison(i, 0);
        }
        if (m[i][w - 1]) {
            poison(i, w - 1);
        }
    }

    for (int i = 0; i < w; ++i) {
        if (m[0][i]) {
            poison(0, i);
        }
        if (m[h - 1][i]) {
            poison(h - 1, i);
        }
    }

    // for (int i = 0; i < h; ++i) {
    //     cout << m[i] << '\n';
    // }

    v.assign(h, vector<int>(w));
    int cur = 1;

    for (int i = 0; i < h; ++i) {
        for (int j = 0; j < w; ++j) {
            if (v[i][j] == 0 && m[i][j]) {
                dfs(i, j, cur);
                ++cur;
            }
        }
    }


    // for (int i = 0; i < h; ++i) {
    //     cout << v[i] << '\n';
    // }

    cout << cur - 1 << '\n';
}

int32_t main() {
    start;

    solve();

    finish;
}
