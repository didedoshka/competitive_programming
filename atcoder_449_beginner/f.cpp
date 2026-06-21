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

struct Event {
    int r;
    int delta;
    int cL, cR;
};

struct SegmentTree {
    int n;
    vector<int> cover;
    vector<long long> len;
    vector<long long> xs;

    void init(vector<long long> xs_) {
        xs = std::move(xs_);
        sort(xs.begin(), xs.end());
        xs.erase(unique(xs.begin(), xs.end()), xs.end());
        // xs stores boundaries. number of segments = xs.size()-1
        n = (int)xs.size() - 1;
        if (n < 0) n = 0;
        int cap = n > 0 ? n : 1;
        cover.assign(4 * cap, 0);
        len.assign(4 * cap, 0);
    }

    void pull(int idx, int l, int r) {
        if (l >= r) return;
        if (cover[idx] > 0) {
            len[idx] = xs[r] - xs[l];
        } else if (l + 1 == r) {
            len[idx] = 0;
        } else {
            len[idx] = len[idx << 1] + len[idx << 1 | 1];
        }
    }

    void update(int idx, int l, int r, int ql, int qr, int val) {
        if (ql >= r || qr <= l) return;
        if (ql <= l && r <= qr) {
            cover[idx] += val;
            pull(idx, l, r);
            return;
        }
        int mid = (l + r) >> 1;
        update(idx << 1, l, mid, ql, qr, val);
        update(idx << 1 | 1, mid, r, ql, qr, val);
        pull(idx, l, r);
    }

    // cover interval [L,R) in original coordinate space
    void addInterval(long long L, long long R, int val) {
        if (L >= R) return;
        int l = lower_bound(xs.begin(), xs.end(), L) - xs.begin();
        int r = lower_bound(xs.begin(), xs.end(), R) - xs.begin();
        if (l < r) update(1, 0, n, l, r, val);
    }

    long long coveredLength() const {
        if (n <= 0) return 0;
        return len[1];
    }
};

void solve() {
    int H, W, h, w, N;
    cin >> H >> W >> h >> w >> N;
    vector<pair<int, int>> blacks;
    blacks.reserve(N);
    for (int i = 0; i < N; i++) {
        int r, c;
        cin >> r >> c;
        blacks.emplace_back(r, c);
    }

    int maxR0 = H - h + 1;
    int maxC0 = W - w + 1;
    if (maxR0 <= 0 || maxC0 <= 0) {
        cout << 0;
        return;
    }

    vector<Event> events;
    events.reserve(N * 2 + 2);
    vector<long long> xs;
    xs.reserve(N * 2 + 10);

    for (auto &p : blacks) {
        int r = p.first;
        int c = p.second;
        int rowL = max(1LL, (long long)r - h + 1);
        int rowR = min((long long)r, (long long)maxR0);
        if (rowL > rowR) continue;
        int colL = max(1LL, (long long)c - w + 1);
        int colR = min((long long)c, (long long)maxC0);
        if (colL > colR) continue;
        events.push_back({rowL, +1, colL, colR});
        if (rowR + 1 <= maxR0) {
            events.push_back({rowR + 1, -1, colL, colR});
        }
        xs.push_back(colL);
        xs.push_back((long long)colR + 1);
    }

    // Always include full span boundaries to avoid empty compression
    xs.push_back(1);
    xs.push_back((long long)maxC0 + 1);

    sort(events.begin(), events.end(), [](auto &a, auto &b) {
        return a.r < b.r;
    });

    SegmentTree seg;
    seg.init(xs);

    long long result = 0;
    int curRow = 1;
    size_t ei = 0;
    while (curRow <= maxR0) {
        int nextRow = maxR0 + 1;
        if (ei < events.size()) nextRow = min(nextRow, events[ei].r);
        if (curRow < nextRow) {
            long long rows = (long long)nextRow - curRow;
            long long covered = seg.coveredLength();
            long long freeCols = (long long)maxC0 - covered;
            if (freeCols > 0) result += freeCols * rows;
            curRow = nextRow;
        }
        while (ei < events.size() && events[ei].r == curRow) {
            long long L = events[ei].cL;
            long long R = (long long)events[ei].cR + 1;
            seg.addInterval(L, R, events[ei].delta);
            ei++;
        }
    }

    cout << result;
}

int32_t main() {
    start;

    solve();

    finish;
}

