#include <algorithm>
#include <bitset>
#include <cassert>
#include <cmath>
#include <cstdint>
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

// map<pair<int, char>, int> m;
vector<int> len;
vector<vector<int>> a;
vector<vector<int>> xa;
vector<vector<int>> ya;

int request_recurse(char ch, int p, int lev) {
    if (lev == 0) {
        return xa[p][ch];
    }
    if (lev == 1) {
        return ya[p][ch];
    }
    if (p == len[lev]) {
        return a[lev][ch];
    }
    if (p > len[lev - 1]) {
        return request_recurse(ch, p - len[lev - 1], lev - 2) + a[lev - 1][ch];
    } else {
        return request_recurse(ch, p, lev - 1);
    }
}

int request(char ch, int p) {
    int lev = distance(len.begin(), lower_bound(len.begin() + 1, len.end(), p));
    return request_recurse(ch, p, lev);
}

// vector<pair<int, char>> l;
const int M = 26;

void solve() {
    string x, y;
    cin >> x >> y;
    xa.assign(x.size() + 1, vector<int>(M));
    for (int i = 1; i <= x.size(); ++i) {
        xa[i] = xa[i - 1];
        ++xa[i][x[i - 1] - 'a'];
    }

    ya.assign(y.size() + 1, vector<int>(M));
    for (int i = 1; i <= y.size(); ++i) {
        ya[i] = ya[i - 1];
        ++ya[i][y[i - 1] - 'a'];
    }


    len.resize(2);
    a.assign(2, vector<int>(M));


    len[0] = x.size();
    for (int i = 0; i < x.size(); ++i) {
        ++a[0][x[i] - 'a'];
    }

    len[1] = y.size();
    for (int i = 0; i < y.size(); ++i) {
        ++a[1][y[i] - 'a'];
    }

    {
        int i = 2;
        while (true) {
            int result = 0;
            if (__builtin_add_overflow(len[i - 1], len[i - 2], &result)) {
                len.push_back(INT64_MAX);
                break;
            } else {
                len.push_back(result);
                a.emplace_back(M);
                for (int j = 0; j < M; ++j) {
                    a[i][j] = a[i - 1][j] + a[i - 2][j];
                }
            }
            ++i;
        }
    }

    // cout << len << '\n';

    int q;
    cin >> q;
    vector<tuple<int, int, char>> req(q);
    for (int i = 0; i < q; ++i) {
        cin >> get<0>(req[i]) >> get<1>(req[i]) >> get<2>(req[i]);
        get<2>(req[i]) -= 'a';
        int lres = request(get<2>(req[i]), get<0>(req[i]) - 1);
        int rres = request(get<2>(req[i]), get<1>(req[i]));
        cout << rres - lres << '\n';
    }
}

int32_t main() {
    start;

    solve();

    finish;
}
