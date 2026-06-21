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
    int n, m;
    cin >> n >> m;
    int s = 0;
    vector<vector<int>> a(n, vector<int>(m));
    vector<int> b(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        b[i] = accumulate(a[i].begin(), a[i].end(), 0ll);
        s += b[i];
    }
    int half = (s / 2);
    cout << half * (s - half) << '\n';
    int i;
    for (i = 0; i < n; ++i) {
        if (b[i] > half) {
            break;
        }
        half -= b[i];
        cout << 'D';
    }
    int j = m;
    if (half != 0) {
        for (j = m - 1; j >= 0; --j) {
            half -= a[i][j];
            if (half == 0) {
                break;
            }
        }
    }
    cout << string(j, 'R');
    cout << 'D';
    cout << string(m - j, 'R');
    cout << string(n - i - 1, 'D');
    cout << '\n';
}

int32_t main() {
    start;

    solve();

    finish;
}
