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
    vector<int> a(n);
    vector<int> b = a;
    sort(b.begin(), b.end());
    for (int i = 0; i < n; ++i) {
        a[i] = distance(b.begin(), lower_bound(b.begin(), b.end(), a[i]));
    }
    map<int, int> d;
    cin >> a;
    for (int i = 0; i < n; ++i) {
        ++d[a[i]];
    }
    int q;
    cin >> q;
    vector<pair<int, int>> x(q);
    vector<int> ans(q);
    for (int i = 0; i < q; ++i) {
        cin >> x[i].first;
        --x[i].first;
        x[i].second = i;
    }
    vector<int> al;
    int c = n;

    vector<pair<int, int>> o;
    for (auto [k, v] : d) {
        o.emplace_back(v, k);
    }
    int pc = c;
    int ca = 1;

    sort(o.rbegin(), o.rend());
    sort(x.begin(), x.end());
    for (int i = 0; i < q; ++i) {
        int y = x[i].first;
        if (y < n) {
            ans[x[i].second] = a[y];
        }
        while (y > c && !o.empty()) {
            pc = c;
            auto [v, k] = o.back();
            o.pop_back();
            c += (v - ca) * al.size();
            ca = v;
        }
        if (o.empty()) {
            pc = c;
        }
        int j = (y - pc) % al.size();
        ans[x[i].second] = al[j];
        // if (y < c) {
        // }
    }
}

int32_t main() {
    start;

    solve();

    finish;
}
