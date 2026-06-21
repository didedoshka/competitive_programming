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
#define double long double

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
    vector<int> b(n);
    vector<int> c(n);
    int d = 0;
    for (int i = 0; i < n; ++i) {
        cin >> a[i] >> b[i] >> c[i];
        if (a[i] / b[i] > a[d] / b[d]) {
            d = i;
        }
    }
    int e = -1;
    for (int i = 0; i < n; ++i) {
        if (c[i] != c[d]) {
            if (e == -1 || (a[d] + a[i]) / (b[d] + b[i]) > (a[d] + a[e]) / (b[d] + b[e])) {
                e = i;
            }
        }
    }
    cout << d + 1 << ' ' << e + 1 << '\n';
    // int n;
    // cin >> n;
    // vector<vector<tuple<int, int, int>>> a(n);
    // multiset<tuple<double, int, int, int, int>> b;
    // for (int i = 0; i < n; ++i) {
    //     int c1, c2, c3;
    //     cin >> c1 >> c2 >> c3;
    //     --c3;
    //     a[c3].push_back({c1, c2, i});
    //     b.insert({c1/c2, c1, c2, c3, i});
    // }
    // int ans = 0;
    // pair<int, int> ans_;
    // while (!b.empty()) {
    //     auto [a1, a2, a3, a4, a5] = *b.rbegin();
    //     for (auto [b1, b2, b3] : a[a4]) {
    //         b.erase(b.find({b1/b2, b1, b2, a4, b3}));
    //     }
    //     if (b.empty()) {
    //         break;
    //     }
    //     auto [c1, c2, c3, c4, c5] = *b.rbegin();
    //     int cur = (c2 + a2) / (c3 + a3);
    //     if (cur > ans) {
    //         ans = cur;
    //         ans_ = {a5 + 1, c5 + 1};
    //     }
    // }
    // cout << ans_.first << ' ' << ans_.second << '\n';
}

int32_t main() {
    start;

    solve();

    finish;
}
