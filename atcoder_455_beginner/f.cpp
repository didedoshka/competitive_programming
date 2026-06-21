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

const int M = 998244353;

struct segtree {
    struct node {
        int sum;
        int prop;
        int sz;
        int val;

        node() {
            sum = 0;
            prop = 0;
            sz = 0;
            val = 0;
        }
    };

    node combine(node lhs, node rhs) {
        node res;
        res.sum = (lhs.sum + rhs.sum) % M;
        res.sz = lhs.sz + rhs.sz;
        res.val = ((lhs.val + rhs.val) % M + ((lhs.sum * rhs.sum) % M)) % M;
        return res;
    }

    void propagate_calc(node &node, int v) {
        node.prop = (node.prop + v) % M;
        node.val =
            ((node.val + ((node.sz - 1) * node.sum % M * v) % M) % M + ((node.sz * (node.sz - 1) / 2 * v % M) * v) % M) % M;
        node.sum = (node.sum + node.sz * v) % M;
    }

    int size;
    vector<node> tree;

    segtree(int n) {
        size = 1;
        while (size < n) {
            size *= 2;
        }
        tree.resize(2 * size - 1);
        build(0, 0, size, n);
    }

    void propagate(int x) {
        if (x > size - 2) {
            return;
        } else {
            propagate_calc(tree[2 * x + 1], tree[x].prop);
            propagate_calc(tree[2 * x + 2], tree[x].prop);

            tree[x].prop = 0;
        }
    }

    void build(int x, int lx, int rx, int r) {
        if (r <= lx) {
            return;
        }
        if (rx - lx == 1) {
            tree[x].sz = 1;
            return;
        }
        int m = (lx + rx) / 2;
        build(2 * x + 1, lx, m, r);
        build(2 * x + 2, m, rx, r);
        tree[x].sz = tree[2 * x + 1].sz + tree[2 * x + 2].sz;
    }

    void set(int l, int r, int v, int x, int lx, int rx) {
        if (rx <= l || r <= lx) {
            return;
        }
        propagate(x);
        if (l <= lx && rx <= r) {
            propagate_calc(tree[x], v);
            return;
        }
        int m = (lx + rx) / 2;
        set(l, r, v, 2 * x + 1, lx, m);
        set(l, r, v, 2 * x + 2, m, rx);
        tree[x] = combine(tree[2 * x + 1], tree[2 * x + 2]);
    }

    void set(int l, int r, int v) {
        set(l, r, v, 0, 0, size);
    }

    node get(int l, int r, int x, int lx, int rx) {
        if (rx <= l || r <= lx) {
            return node{};
        }
        propagate(x);
        if (l <= lx && rx <= r) {
            return tree[x];
        }
        int m = (lx + rx) / 2;
        node lhs = get(l, r, 2 * x + 1, lx, m);
        node rhs = get(l, r, 2 * x + 2, m, rx);
        return combine(lhs, rhs);
    }

    int get(int l, int r) {
        return get(l, r, 0, 0, size).val;
    }
};

void solve() {
    int n, q;
    cin >> n >> q;
    segtree sgt(n);
    while (q--) {
        int l, r, a;
        cin >> l >> r >> a;
        --l;
        sgt.set(l, r, a);
        cout << sgt.get(l, r) << '\n';
    }
}

int32_t main() {
    start;

    solve();

    finish;
}
