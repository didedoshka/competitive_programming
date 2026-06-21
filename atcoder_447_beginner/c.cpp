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
    string s, t;
    cin >> s >> t;
    string s2, t2;
    vector<int> s3 = {0};
    vector<int> t3 = {0};
    for (int i = 0; i < s.size(); ++i) {
        if (s[i] != 'A') {
            s2.push_back(s[i]);
            s3.emplace_back();
        } else {
            ++s3.back();
        }
    }

    for (int i = 0; i < t.size(); ++i) {
        if (t[i] != 'A') {
            t2.push_back(t[i]);
            t3.emplace_back();
        } else {
            ++t3.back();
        }
    }

    if (s2 != t2) {
        cout << -1 << '\n';
        return;
    }

    int ans = 0;

    for (int i = 0; i < s3.size(); ++i) {
        ans += abs(s3[i] - t3[i]);
    }

    // cout << s3 << '\n';
    // cout << t3 << '\n';
    //
    cout << ans << '\n';
}

int32_t main() {
    start;

    solve();

    finish;
}

