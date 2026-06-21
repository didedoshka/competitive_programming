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

const i64 N = 1e5 + 100;
i64 p[N];
i64 s[N];

i64 segments(i64 n) {
    return n * (n - 1) / 2;
}

i64 cur_ans = 0;

i64 leader(i64 v) {
    return (p[v] == v) ? v : p[v] = leader(p[v]);
}

void unite(i64 a, i64 b) {
    a = leader(a), b = leader(b);
    if (s[a] > s[b]) {
        swap(a, b);
    }
    cur_ans -= segments(s[b]);
    cur_ans -= segments(s[a]);
    s[b] += s[a];
    cur_ans += segments(s[b]);
    p[a] = b;
}

void solve() {
    i64 n;
    cin >> n;
    vector<i64> a(n);
    cin >> a;
    cur_ans = 0;

    for (i64 i = 0; i < n; i++) {
        p[i] = i;
        s[i] = 1;
    }

    set<pair<i64, i64>> b;

    for (i64 i = 0; i < n - 1; ++i) {
        b.insert({-abs(a[i] - a[i + 1]), i});
    }

    vector<i64> ans(n - 1);
    for (i64 i = n - 1; i >= 1; --i) {
        while (!b.empty() && -b.begin()->first == i) {
            unite(b.begin()->second, b.begin()->second + 1);
            b.erase(b.begin());
        }
        ans[i - 1] = cur_ans;
    }
    cout << ans << '\n';
}

i32 main() {
    start;

    i64 t;
    cin >> t;
    while (t--) {
        solve();
    }

    finish;
}
