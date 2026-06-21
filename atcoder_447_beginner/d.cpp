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
    string s;
    cin >> s;
    vector<int> d(s.size());

    vector<deque<int>> v(3);
    for (int i = 0; i < s.size(); ++i) {
        d[i] = s[i] - 'A';
        v[d[i]].push_back(i);
    }

    int ans = 0;
    while (true) {
        if (v[0].empty()) {
            break;
        }
        int a = v[0].front();
        v[0].pop_front();

        while (!v[1].empty() && v[1].front() < a) {
            v[1].pop_front();
        }
        if (v[1].empty()) {
            break;
        }
        int b = v[1].front();
        v[1].pop_front();

        while (!v[2].empty() && v[2].front() < b) {
            v[2].pop_front();
        }
        if (v[2].empty()) {
            break;
        }
        v[2].pop_front();
        ans += 1;
    }

    cout << ans << '\n';
}

int32_t main() {
    start;

    solve();

    finish;
}
