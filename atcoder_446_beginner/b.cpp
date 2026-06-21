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
    set<int> a;
    for (int i = 1; i < m+1; ++i) {
        a.insert(i);
    }

    for (int i = 0; i < n; ++i) {
        int l;
        cin >> l;
        vector<int> b(l);
        cin >> b;
        bool flag = false;
        for (int j = 0; j < l; ++j) {
            if (a.contains(b[j])) {
                a.erase(b[j]);
                cout << b[j] << '\n';
                flag = true;
                break;
            }
        }
        if (!flag) {
            cout << 0 << '\n';
        }
    }
}

int32_t main() {
    start;

    solve();

    finish;
}

