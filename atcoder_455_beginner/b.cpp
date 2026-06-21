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
    int h, w;
    cin >> h >> w;
    vector<string> a(h);
    cin >> a;
    int ans = 0;
    for (int h1 = 0; h1 < h; ++h1) {
        for (int h2 = h1; h2 < h; ++h2) {
            for (int w1 = 0; w1 < w; ++w1) {
                for (int w2 = w1; w2 < w; ++w2) {
                    bool flag = true;
                    for (int i = h1; i <= h2; ++i) {
                        for (int j = w1; j <= w2; ++j) {
                            if (a[i][j] != a[h1 + h2 - i][w1 + w2 - j]) {
                                flag = false;
                            }
                        }
                    }
                    if (flag) {
                        // cout << h1 << ' ' << h2 << ' ' << w1 << ' ' << w2 << '\n';
                        ans += 1;
                    }
                }
            }
        }
    }

    cout << ans << '\n';
}

int32_t main() {
    start;

    solve();

    finish;
}

