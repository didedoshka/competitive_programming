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
    int n, d;
    cin >> n >> d;
    vector<int> a(n);
    cin >> a;
    vector<int> b(n);
    cin >> b;

    deque<pair<int, int>> deq;

    for (int i = 0; i < n; ++i) {
        deq.push_back({a[i], i});
        while (b[i] != 0) {
            int deductible = min(deq.front().first, b[i]);
            b[i] -= deductible;
            deq.front().first -= deductible;
            if (deq.front().first == 0) {
                deq.pop_front();
            }
        }

        while (!deq.empty() && i - deq.front().second >= d) {
            deq.pop_front();
        }
    }

    int ans = 0;
    for (auto [k, v] : deq) {
        ans += k;
    }

    cout << ans << '\n';
}

int32_t main() {
    start;

    int t;
    cin >> t;
    while (t--) {
        solve();
    }

    finish;
}
