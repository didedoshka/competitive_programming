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
    int n, l, r;
    cin >> n >> l >> r;
    vector<vector<int>> a(26, vector<int>(n + 1));
    string s;
    cin >> s;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < 26; ++j) {
            a[j][i + 1] = a[j][i];
        }
        a[s[i] - 'a'][i + 1] += 1;
    }

    int ans = 0;

    for (int i = 0; i < n; ++i) {
        int ch = s[i] - 'a';
        // cout << a[ch][min(n, i + r + 1)] - a[ch][min(n - 1, i + l)] << '\n';
        ans += a[ch][min(n, i + r + 1)] - a[ch][min(n, i + l)];
    }
    cout << ans << '\n';
}

int32_t main() {
    start;

    solve();

    finish;
}

