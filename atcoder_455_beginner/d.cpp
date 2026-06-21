#include <algorithm>
#include <bitset>
#include <cassert>
#include <cmath>
#include <ctime>
#include <iostream>
#include <list>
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

struct Node {
    int next;
    int pile;
};

void solve() {
    int n, q;
    cin >> n >> q;
    vector<Node> a(n);
    // map<int, Node*> m;
    for (int i = 0; i < n; ++i) {
        a[i] = {-1, i};
    }
    for (int i = 0; i < q; ++i) {
        int c, p;
        cin >> c >> p;
        --c;
        --p;
        a[c].next = p;
    }

    vector<bool> is_leave(n, true);
    for (int i = 0; i < n; ++i) {
        if (a[i].next != -1) {
            is_leave[a[i].next] = false;
        }
    }
    // cout << is_leave << '\n';

    vector<int> ans(n);
    for (int i = 0; i < n; ++i) {
        if (is_leave[i]) {
            int cur = 1;
            int j = i;
            while (a[j].next != -1) {
                j = a[j].next;
                cur += 1;
            }
            ans[a[j].pile] = cur;
        }
    }

    cout << ans << '\n';
}

int32_t main() {
    start;

    solve();

    finish;
}
