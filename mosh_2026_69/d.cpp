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

const int N = 26;

int n, k;
vector<string> v;

int ans;
string ans_str;

void process(int cur) {
    string cur_str(n, '0');
    bool flag = true;
    for (int i = 0; i < cur; ++i) {
        vector<int> c(N);
        for (int j = 0; j < n / cur; ++j) {
            vector<int> e(N);
            for (int l = 0; l < k; ++l) {
                e[v[l][j * cur + i] - 'a'] = 1;
            }
            for (int l = 0; l < N; ++l) {
                c[l] += e[l];
            }
        }
        bool possible = false;
        for (int j = 0; j < N; ++j) {
            if (c[j] == n / cur) {
                for (int l = 0; l < n / cur; ++l) {
                    cur_str[cur * l + i] = 'a' + j;
                }
                possible = true;
                break;
            }
        }
        if (!possible) {
            flag = false;
            break;
        }
    }
    if (flag) {
        if (cur < ans) {
            ans = cur;
            ans_str = cur_str;
        }
    }
}

void solve() {
    cin >> n >> k;
    v.resize(k);
    cin >> v;

    ans = n;
    ans_str = v[0];

    for (int d = 1; d * d <= n; ++d) {
        if (n % d == 0) {
            process(d);
            process(n / d);
        }
    }

    cout << ans_str;
}

int32_t main() {
    start;

    solve();

    finish;
}
