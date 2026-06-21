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
    int n, b;
    cin >> n >> b;
    int sum = 0;
    int ans = INT64_MAX;
    set<int> s;
    int eff = 0;
    for (int i = 1; i <= n; ++i) {
        int a;
        cin >> a;
        s.insert(a);
        sum += a;
        ++eff;
        int c = (b + i - 1) / i;
        while (!s.empty() && *s.rbegin() > c) {
            auto to_erase = --s.end();
            sum -= *to_erase;
            --eff;
            s.erase(to_erase);
        }
        ans = min(ans, c * eff - sum);
    }
    cout << ans << '\n';
}

int32_t main() {
    start;

    solve();

    finish;
}
