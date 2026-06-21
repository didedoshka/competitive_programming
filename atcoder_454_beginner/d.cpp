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

string can(string a) {
    int n = a.size();
    vector<int> result(n, 0);
    for (int i = 0; i < n; ++i) {
        if (a[i] == 'x' && a[i + 1] == 'x') {
            int k = 1;
            while (i - k >= 0 && a[i - k] == '(' && i + 1 + k < n && a[i + 1 + k] == ')') {
                result[i - k] = 1;
                result[i + 1 + k] = 1;
                ++k;
            }
        }
    }

    string b;
    for (int i = 0; i < n; ++i) {
        if (!result[i]) {
            b.push_back(a[i]);
        }
    }
    return b;
}

void solve() {
    string a, b;
    cin >> a >> b;
    auto a1 = can(a);
    auto b1 = can(b);
    if (a1 == b1) {
        cout << "Yes\n";
    } else {
        cout << "No\n";
    }
}

int32_t main() {
    start;

    int q;
    cin >> q;
    while (q--) {
        solve();
    }

    finish;
}
