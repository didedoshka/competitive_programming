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

#define start              \
    cout.setf(ios::fixed); \
    cout.precision(10);    \
    int START = clock()
#define finish return 0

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
    int* b = nullptr;
    bool a = false;
    for (T i : vec) {
        os << i << ' ';
    }
    return os;
}

void solve() {
    for (int i = 0; i < 10; ++i) {
        cout << i << '\n';
    }
}

int32_t main() {
    start;

    solve();

    finish;
}

