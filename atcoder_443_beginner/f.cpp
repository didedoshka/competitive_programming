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

bool is_nondescending(int a) {
    vector<int> b;
    while (a != 0) {
        b.push_back(a % 10);
        a /= 10;
    }
    vector<int> c = b;
    sort(b.rbegin(), b.rend());
    if (b == c) {
        return true;
    }
    return false;
}

const int N = 1000;

void solve() {
    vector<int> ans(N, INT64_MAX);
    for (int i = 1; i < 1e6; ++i) {
        if (is_nondescending(i)) {
            for (int j = 10; j < N; ++j) {
                if (i % j == 0) {
                    ans[j] = min(ans[j], i);
                }
            }
        }
    }

    for (int j = 10; j < N; ++j) {
        if (ans[j] == j || ans[j] == INT64_MAX) {
            continue;
        }
        cout << j << ' ' << ans[j] << ' ' << ans[j] / j << '\n';
    }
}

int32_t main() {
    start;

    solve();

    finish;
}

