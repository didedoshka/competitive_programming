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
    vector<vector<int>> a(n, vector<int>(m));
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    vector<vector<int>> dp1(n, vector<int>(m, INT64_MIN));
    dp1[0][0] = a[0][0];
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (i - 1 >= 0) {
                dp1[i][j] = max(dp1[i][j], dp1[i - 1][j] + a[i][j]);
            }
            if (j - 1 >= 0) {
                dp1[i][j] = max(dp1[i][j], dp1[i][j - 1] + a[i][j]);
            }
        }
    }

    vector<vector<int>> dp2(n, vector<int>(m, INT64_MIN));
    dp2[n - 1][m - 1] = a[n - 1][m - 1];
    for (int i = n - 1; i >= 0; --i) {
        for (int j = m - 1; j >= 0; --j) {
            if (i + 1 < n) {
                dp2[i][j] = max(dp2[i][j], dp2[i + 1][j] + a[i][j]);
            }
            if (j + 1 < m) {
                dp2[i][j] = max(dp2[i][j], dp2[i][j + 1] + a[i][j]);
            }
        }
    }

    vector<vector<int>> dp3(n, vector<int>(m, INT64_MIN));
    for (int i = 0; i < n - 1; ++i) {
        for (int j = 0; j < m; ++j) {
            if (j - 1 >= 0) {
                dp3[i][j] = dp3[i][j - 1];
            }
            dp3[i][j] = max(dp3[i][j], dp1[i][j] + dp2[i + 1][j]);
        }
    }

    vector<vector<int>> dp4(n, vector<int>(m, INT64_MIN));
    for (int j = 0; j < m - 1; ++j) {
        for (int i = 0; i < n; ++i) {
            if (i - 1 >= 0) {
                dp4[i][j] = dp4[i - 1][j];
            }
            dp4[i][j] = max(dp4[i][j], dp1[i][j] + dp2[i][j + 1]);
        }
    }

    vector<pair<int, int>> way = {{n - 1, m - 1}};
    int best = dp1[n - 1][m - 1];
    {
        int i = n - 1;
        int j = m - 1;
        while (!(i == 0 && j == 0)) {
            int left = INT64_MIN;
            if (j != 0) {
                left = dp1[i][j - 1];
            }
            int up = INT64_MIN;
            if (i != 0) {
                up = dp1[i - 1][j];
            }
            if (left > up) {
                j--;
            } else {
                i--;
            }
            way.push_back({i, j});
        }
    }

    int ans = best;
    for (auto [i, j] : way) {
        if (a[i][j] > 0) {
            int cur = best - 2 * a[i][j];
            if (j != m - 1 && i != 0) {
                cur = max(cur, dp4[i - 1][j]);
            }
            if (i != n - 1 && j != 0) {
                cur = max(cur, dp3[i][j - 1]);
            }
            ans = min(ans, cur);
        }
    }

    cout << ans << '\n';
}

int32_t main() {
    start;

    solve();

    finish;
}
