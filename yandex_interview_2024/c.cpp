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

#ifdef DDD
#define start              \
    cout.setf(ios::fixed); \
    cout.precision(10);    \
    i32 START = clock()
#define finish                                                               \
    cout << "\ntime: " << (clock() - START) / (d80)(CLOCKS_PER_SEC) << '\n'; \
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

using i32 = int32_t;
using i64 = int64_t;
using u32 = uint32_t;
using u64 = uint64_t;
using d80 = long double;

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
    i32 n;
    cin >> n;
    vector<pair<i32, i32>> ab(n);
    vector<i32> max_a(2 * n + 1);
    vector<i32> max_b(2 * n + 1);
    for (i32 i = 0; i < n; ++i) {
        cin >> ab[i].first >> ab[i].second;
    }

    sort(ab.begin(), ab.end());

    {
        i32 j = 0;
        for (i32 i = 1; i < 2 * n + 1; ++i) {
            max_a[i] = max_a[i - 1];
            while (j != n && ab[j].first == i) {
                max_a[i] = max(max_a[i], ab[j].second);
                j += 1;
            }
        }
    }

    sort(ab.begin(), ab.end(), [](const pair<i32, i32> &a, const pair<i32, i32> &b) { return a.second < b.second; });

    {
        i32 j = 0;
        for (i32 i = 1; i < 2 * n + 1; ++i) {
            max_b[i] = max_b[i - 1];
            while (j != n && ab[j].second == i) {
                max_b[i] = max(max_b[i], ab[j].first);
                j += 1;
            }
        }
    }

    // cout << max_a << '\n';
    // cout << max_b << '\n';

    i32 ans = 0;
    for (i32 i = 0; i < n; ++i) {
        if (max_a[ab[i].first - 1] < ab[i].second && max_b[ab[i].second - 1] < ab[i].first) {
            ans += 1;
        }
    }

    cout << ans << '\n';
}

i32 main() {
    start;

    solve();

    finish;
}
