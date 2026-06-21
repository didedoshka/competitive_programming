#include <algorithm>
#include <bitset>
#include <cassert>
#include <cmath>
#include <ctime>
#include <iostream>
#include <map>
#include <unordered_map>
#include <unordered_set>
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

const int N = 10000005;
vector<bool> sieve;
vector<int> primes;

const int M = 998244353;

int binpow(int a, int k) {
    if (k == 0) {
        return 1;
    }
    if (k % 2 == 0) {
        int b = binpow(a, k / 2);
        return b * b % M;
    } else {
        return a * binpow(a, k - 1) % M;
    }
}

int inv(int a) {
    return binpow(a, M - 2);
}

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    cin >> a;

    vector<unordered_set<int>> mx(n);
    unordered_map<int, pair<pair<int, int>, pair<int, int>>> b;

    for (int i = 0; i < n; ++i) {
        int x = a[i];
        for (int j = 0; j < primes.size() && primes[j] * primes[j] <= x; ++j) {
            int prime = primes[j];
            int k = 0;
            while (x % prime == 0) {
                x /= prime;
                k++;
            }

            if (b[prime].first.first < k) {
                if (b[prime].first.first != 0) {
                    mx[b[prime].first.second].erase(prime);
                    b[prime].second.first = b[prime].first.first;
                    b[prime].second.second = b[prime].first.second;
                }
                b[prime].first.first = k;
                b[prime].first.second = i;
                mx[i].insert(prime);
            } else if (b[prime].second.first < k) {
                b[prime].second.first = k;
                b[prime].second.second = i;
            }
        }

        if (x != 1) {
            int prime = x;
            int k = 1;

            if (b[prime].first.first < k) {
                if (b[prime].first.first != 0) {
                    mx[b[prime].first.second].erase(prime);
                    b[prime].second.first = b[prime].first.first;
                    b[prime].second.second = b[prime].first.second;
                }
                b[prime].first.first = k;
                b[prime].first.second = i;
                mx[i].insert(prime);
            } else if (b[prime].second.first < k) {
                b[prime].second.first = k;
                b[prime].second.second = i;
            }
        }
    }

    int ans = 1;
    for (int i = 0; i < n; ++i) {
        for (auto j : mx[i]) {
            ans = ans * binpow(j, b[j].first.first) % M;
        }
    }
    int prev_ans = ans;

    for (int i = 0; i < n; ++i) {
        ans = prev_ans;
        for (auto j : mx[i]) {
            ans = ans * inv(binpow(j, b[j].first.first)) % M;
            ans = ans * binpow(j, b[j].second.first) % M;
        }
        cout << ans << ' ';
    }
    cout << '\n';
}

int32_t main() {
    start;

    sieve.assign(N, true);
    sieve[0] = false;
    sieve[1] = false;
    for (int i = 2; i < N; ++i) {
        if (sieve[i]) {
            primes.push_back(i);
            for (int j = i * i; j < N; j += i) {
                sieve[j] = false;
            }
        }
    }

    int t;
    cin >> t;
    while (t--) {
        solve();
    }

    finish;
}
