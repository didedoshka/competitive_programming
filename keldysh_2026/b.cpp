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
    int k, n;
    cin >> k >> n;
    int ans = 0;
    set<int> s;
    for (int i = 0; i < k; ++i) {
        for (int j = 0; j < n; ++j) {
            int a;
            cin >> a;
            if (s.size() < k) {
                s.insert(a);
            } else if (*s.begin() < a) {
                s.erase(s.begin());
                s.insert(a);
            }
        }
    }
    cout << accumulate(s.begin(), s.end(), 0ll) << '\n';
}

int32_t main() {
    start;

    solve();

    finish;
}
