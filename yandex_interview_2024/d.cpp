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
    string a;

    cin >> n >> a;

    vector<i32> look_right(n + 1);
    vector<i32> look_left(n + 1);

    for (i32 i = n - 1; i >= 0; --i) {
        if (a[i] == 'F') {
            look_right[i] = look_right[i + 1] + 1;
            look_left[i] = look_left[i + 1] - 1;
        } else if (a[i] == 'L') {
            look_left[i] = look_left[i + 1];
            look_right[i] = look_left[i + 1];
        } else {
            look_left[i] = look_right[i + 1];
            look_right[i] = look_right[i + 1];
        }
    }

    // cout << look_left << '\n';
    // cout << look_right << '\n';

    map<i32, bool> m;
    i32 cur = 0;
    bool right = true;

    for (i32 i = 0; i < n; ++i) {
        if (right) {
            if (a[i] != 'F') {
                m[cur + 1 + look_right[i + 1]] = true;
            }
            if (a[i] != 'R') {
                m[cur + look_right[i + 1]] = true;
            }
            if (a[i] != 'L') {
                m[cur + look_left[i + 1]] = true;
            }
        } else {
            if (a[i] != 'F') {
                m[cur - 1 + look_left[i + 1]] = true;
            }
            if (a[i] != 'R') {
                m[cur + look_right[i + 1]] = true;
            }
            if (a[i] != 'L') {
                m[cur + look_left[i + 1]] = true;
            }
        }

        if (a[i] == 'L') {
            right = false;
        } else if (a[i] == 'R') {
            right = true;
        } else {
            cur += (right ? 1 : -1);
        }
    }

    cout << m.size() << '\n';
}

i32 main() {
    start;

    solve();

    finish;
}
