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

void solve() {
    int n, c;
    cin >> n >> c;
    --c;
    vector<string> a(n);
    cin >> a;

    vector<vector<int>> dp0(n, vector<int>(n));
    vector<vector<int>> dp1(n, vector<int>(n));

    vector<vector<int>> full(n, vector<int>(n));
    for (int j = 0; j < n; ++j) {
        for (int i = n - 1; i >= 0; --i) {
            if (i != n - 1) {
                full[i][j] = full[i + 1][j];
            }
            if (a[i][j] == '#') {
                full[i][j] = 1;
            }
        }
    }

    dp0[n - 1][c] = 1;
    dp1[n - 1][c] = 1;

    for (int i = n - 2; i >= 0; --i) {
        for (int j = 0; j < n; ++j) {
            if (a[i][j] == '.') {
                if (j != 0) {
                    dp0[i][j] = max(dp0[i][j], dp0[i + 1][j - 1]);
                }
                dp0[i][j] = max(dp0[i][j], dp0[i + 1][j]);
                if (j != n - 1) {
                    dp0[i][j] = max(dp0[i][j], dp0[i + 1][j + 1]);
                }

                if (!full[i + 1][j]) {
                    dp1[i][j] = dp0[i][j];
                } else {
                    dp1[i][j] = dp1[i + 1][j];
                    dp0[i][j] = max(dp0[i][j], dp1[i][j]);
                }
            } else {
                if (!full[i + 1][j]) {
                    if (j != 0) {
                        dp0[i][j] = max(dp0[i][j], dp0[i + 1][j - 1]);
                    }
                    dp0[i][j] = max(dp0[i][j], dp0[i + 1][j]);
                    if (j != n - 1) {
                        dp0[i][j] = max(dp0[i][j], dp0[i + 1][j + 1]);
                    }
                    dp1[i][j] = dp0[i][j];
                } else {
                    dp1[i][j] = dp1[i + 1][j];
                    dp0[i][j] = max(dp0[i][j], dp1[i][j]);
                }
            }
        }
    }

    // for (int i = 0; i < n; ++i) {
    //     cout << dp0[i] << '\n';
    // }
    for (int i = 0; i < n; ++i) {
        cout << dp0[0][i];
    }
    cout << '\n';
    // cout << dp0[0] << '\n';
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
