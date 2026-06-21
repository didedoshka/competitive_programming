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
    int h, w, n;
    cin >> h >> w >> n;
    vector<tuple<int, int, int>> a(n);
    vector<pair<int, int>> ans(n, {-1, -1});
    for (int i = 0; i < n; ++i) {
        cin >> get<0>(a[i]) >> get<1>(a[i]);
        get<2>(a[i]) = i;
    }
    vector b = a;
    sort(a.rbegin(), a.rend());
    sort(b.rbegin(), b.rend(), [](const tuple<int, int, int> &lhs, const tuple<int, int, int> &rhs) {
        if (get<1>(lhs) == get<1>(rhs)) {
            return get<0>(lhs) < get<0>(rhs);
        }
        return get<1>(lhs) < get<1>(rhs);
    });

    int i = 0;
    int j = 0;

    int x = 1;
    int y = 1;

    while (i < n && j < n) {
        while (i < n && ans[get<2>(a[i])].first != -1) {
            ++i;
        }
        if (i < n && ans[get<2>(a[i])].first == -1 && get<0>(a[i]) == h - x + 1) {
            ans[get<2>(a[i])].first = x;
            ans[get<2>(a[i])].second = y;
            y += get<1>(a[i]);
            ++i;
        }
        while (j < n && ans[get<2>(b[j])].first != -1) {
            ++j;
        }
        if (j < n && ans[get<2>(b[j])].first == -1 && get<1>(b[j]) == w - y + 1) {
            ans[get<2>(b[j])].first = x;
            ans[get<2>(b[j])].second = y;
            x += get<0>(b[j]);
            ++j;
        }
    }

    for (int i = 0; i < n; ++i) {
        cout << ans[i].first << ' ' << ans[i].second << '\n';
    }
}

int32_t main() {
    start;

    solve();

    finish;
}
