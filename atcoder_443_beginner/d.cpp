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
    int n;
    cin >> n;
    vector<int> a(n);
    cin >> a;
    set<pair<int, int>> b;
    for (int i = 0; i < n; ++i) {
        b.insert({a[i], i});
    }

    int ans = 0;

    while (!b.empty()) {
        auto [v, i] = *b.begin();
        b.erase(b.begin());

        if (i != 0) {
            if (a[i - 1] > a[i] && a[i - 1] - a[i] > 1) {
                ans += a[i - 1] - a[i] - 1;
                b.erase({a[i - 1], i - 1});
                a[i - 1] = a[i] + 1;
                b.insert({a[i - 1], i - 1});
            }
        }

        if (i != n - 1) {
            if (a[i + 1] > a[i] && a[i + 1] - a[i] > 1) {
                ans += a[i + 1] - a[i] - 1;
                b.erase({a[i + 1], i + 1});
                a[i + 1] = a[i] + 1;
                b.insert({a[i + 1], i + 1});
            }
        }
    }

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
