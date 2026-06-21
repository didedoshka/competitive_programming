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
    int n;
    cin >> n;
    string s;
    cin >> s;
    map<pair<int, int>, int> abc;
    map<int, int> ab;
    map<int, int> ac;
    map<int, int> bc;

    int abcn = 0;
    int abn = 0;
    int acn = 0;
    int bcn = 0;
    int a = 0;
    int b = 0;
    int c = 0;

    abc[{0, 0}]++;
    ab[0]++;
    ac[0]++;
    bc[0]++;

    for (int i = 0; i < n; ++i) {
        if (s[i] == 'A') {
            ++a;
        } else if (s[i] == 'B') {
            ++b;
        } else {
            ++c;
        }
        // cout << a << ' ' << b << ' ' << c << '\n';
        // cout << bc[c - b] << ' ' << bcn << '\n';
        abcn += abc[{b - a, c - a}];
        abn += ab[b - a];
        acn += ac[c - a];
        bcn += bc[c - b];

        abc[{b - a, c - a}]++;
        ab[b - a]++;
        ac[c - a]++;
        bc[c - b]++;
    }
    // cout << abn << ' ' << acn << ' ' << bcn << ' ' << abcn << '\n';
    cout << n * (n + 1) / 2 - abn - acn - bcn + 2 * abcn << '\n';
}

int32_t main() {
    start;

    solve();

    finish;
}
