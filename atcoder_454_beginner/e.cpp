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
    int n, a, b;
    cin >> n >> a >> b;
    --a;
    --b;
    if (n % 2 != 0) {
        cout << "No\n";
        return;
    }
    if ((a + b) % 2 == 0) {
        cout << "No\n";
        return;
    }

    bool rotate = false;
    if (a + b >= n) {
        rotate = true;
        a = n - a - 1;
        b = n - b - 1;
    }
    bool reflect = false;
    if (a >= b) {
        reflect = true;
        swap(a, b);
    }
    string way;

    vector<vector<bool>> c(n, vector<bool>(n, true));
    vector<vector<char>> w(n, vector<char>(n, ' '));
    c[0][0] = false;
    c[a][b] = false;
    int y = 0;
    int x = 0;
    bool direction = true;
    while (!(y == n - 1 && x == n - 1)) {
        if (y - 1 >= 0 && c[y - 1][x]) {
            w[y][x] = 'U';
            --y;
            c[y][x] = false;
            way.push_back('U');
        } else if (direction && x + 1 < n && c[y][x + 1]) {
            w[y][x] = 'R';
            ++x;
            if (x == n - 1) {
                direction = false;
            }
            c[y][x] = false;
            way.push_back('R');
        } else if (!direction && x - 1 >= 0 && c[y][x - 1]) {
            w[y][x] = 'L';
            --x;
            if (x == 0) {
                direction = true;
            }
            c[y][x] = false;
            way.push_back('L');
        } else {
            w[y][x] = 'D';
            ++y;
            c[y][x] = false;
            way.push_back('D');
        }
    }

    if (rotate) {
        std::reverse(way.begin(), way.end());
    }
    if (reflect) {
        for (int i = 0; i < way.size(); ++i) {
            if (way[i] == 'R') {
                way[i] = 'D';
            } else if (way[i] == 'D') {
                way[i] = 'R';
            } else if (way[i] == 'L') {
                way[i] = 'U';
            } else if (way[i] == 'U') {
                way[i] = 'L';
            }
        }
    }
    cout << "Yes\n";
    cout << way << '\n';
    // cout << way.size() << '\n';
    // for (auto &e : w) {
    //     cout << e << '\n';
    // }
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
