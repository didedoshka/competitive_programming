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

using i32 = int32_t;
using i64 = int64_t;
using u32 = uint32_t;
using u64 = uint64_t;
using f32 = float;
using f64 = double;
using f80 = long double;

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

vector<vector<i64>> d;
const i64 N = 31;

void solve() {
    i64 n, k;
    cin >> n >> k;
    i64 n_len = log2(n);
    i64 possible = 0;
    for (i64 len = 0; len <= n_len; ++len) {
        i64 left = k - len - 1;
        if (left >= 0) {
            if (len == n_len) {
                left = 0;
            }
            // cout << len << ' ' << left << '\n';
            possible += d[len][min(left, len)];
        }
    }
    cout << n - possible << '\n';
}

i32 main() {
    start;

    vector<vector<i64>> c;
    c.resize(N, vector<i64>(N));
    d.resize(N, vector<i64>(N));

    for (i64 n = 0; n < N; ++n) {
        c[n][0] = 1;
        d[n][0] = 1;
    }

    for (i64 n = 0; n < N; ++n) {
        for (i64 k = 1; k <= n; ++k) {
            c[n][k] = c[n - 1][k] + c[n - 1][k - 1];
            d[n][k] = d[n][k - 1] + c[n][k];
        }
    }

    // cout << c;

    i64 t;
    cin >> t;
    while (t--) {
        solve();
    }

    finish;
}
