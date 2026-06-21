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

pair<int, int> intersect(int l1, int r1, int l2, int r2) {
    return {max(l1, l2), min(r1, r2)};
}

void solve() {
    int l, r, d, u;
    cin >> l >> r >> d >> u;
    int ans = 0;
    for (int i = l; i <= r; ++i) {
        if (i == 0) {
            int u2 = u;
            if (u2 % 2 != 0) {
                --u2;
            }
            int d2 = d;
            if (d2 % 2 != 0) {
                ++d2;
            }
            // cout << 0 << ' ' << (u2 - d2 + 2) / 2 << '\n';
            ans += (u2 - d2 + 2) / 2;
            continue;
        }
        int j = abs(i);
        int first = 0;
        int second = 0;
        int third = 0;
        if (u >= j) {
            int d2 = max(d, j);
            if (d2 % 2 != 0) {
                ++d2;
            }
            int u2 = u;
            if (u2 % 2 != 0) {
                --u2;
            }
            first = (u2 - d2 + 2) / 2;
        }
        if (j % 2 == 0) {
            auto [i1, i2] = intersect(min(-j + 1, 0ll), max(j - 1, 0ll), d, u);
            // cout << i1 << ' ' << i2 << '\n';
            second = max(0ll, i2 - i1 + 1);
        }
        if (d <= -j) {
            int u2 = min(u, -j);
            if (u2 % 2 != 0) {
                --u2;
            }
            int d2 = d;
            if (d2 % 2 != 0) {
                ++d2;
            }
            third = (u2 - d2 + 2) / 2;
        }
        // cout << i << ' ' << first << ' ' << second << ' ' << third << '\n';
        ans += first + second + third;
    }

    cout << ans << '\n';
}

int32_t main() {
    start;

    solve();

    finish;
}
