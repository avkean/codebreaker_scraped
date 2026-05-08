#include <bits/stdc++.h>

using namespace std;

#ifdef LOCAL
#include "debug.h"
#else
#define debug(...) 42
#endif

#define file ""

#define mp make_pair
#define fi first
#define se second
#define all(x) x.begin(), x.end()

#define bit(x) (1LL << (x))
#define getbit(x, i) (((x) >> (i)) & 1)
#define popcount __builtin_popcountll

mt19937_64 rd(chrono::steady_clock::now().time_since_epoch().count());
int rand(int l, int r) {
    return l + rd() % (r - l + 1);
}

const int N = 2e5 + 5;
const int mod = (int)1e9 + 7; // 998244353;
const int lg = 25; // lg + 1
const int oo = 1e9;
const long long ooo = 1e18;

template<class X, class Y> bool mini(X &a, Y b) {
    return a > b ? (a = b, true) : false;
}
template<class X, class Y> bool maxi(X &a, Y b) {
    return a < b ? (a = b, true) : false;
}
void add(int &a, int b) {
    a += b;
    if (a >= mod) a -= mod;
    if (a < 0) a += mod;
}

int n;
int px[N], py[N], pu[N], pv[N];
vector<int> coordx, coordy;
vector<int> events[N];

int mx[N << 4], mn[N << 4];
set<int> st[N << 4];
int seen[N];

void pull(int i) {
    mx[i] = max(mx[i << 1], mx[i << 1 | 1]);
    mn[i] = min(mn[i << 1], mn[i << 1 | 1]);

    if (st[i].size()) {
        int c = *st[i].rbegin();
        if (!seen[c]) mx[i] = max(mx[i], c);
        else mn[i] = max(mn[i], c);
    }

    if (mx[i] < mn[i]) mx[i] = 0;
}

void update(int i, int L, int R, int l, int r, int c) {
    if (r < L || l > R) return;
    if (l <= L && R <= r) {
        if (c > 0) st[i].insert(c);
        if (c < 0) st[i].erase(-c);
        pull(i);
        return;
    }

    int M = (L + R) >> 1;
    update(i << 1, L, M, l, r, c);
    update(i << 1 | 1, M + 1, R, l, r, c);
    pull(i);
}    

void update(int l, int r, int c) {
    update(1, 1, (int) coordy.size(), l, r, c);
}

void process() {
    cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> px[i] >> py[i] >> pu[i] >> pv[i];
        coordx.push_back(px[i]);
        coordy.push_back(py[i]);
        coordx.push_back(pu[i]);
        coordy.push_back(pv[i]);
    }

    sort(all(coordx));
    coordx.resize(unique(all(coordx)) - coordx.begin());
    sort(all(coordy));
    coordy.resize(unique(all(coordy)) - coordy.begin());

    auto getx = [&] (int c) {
        return lower_bound(all(coordx), c) - coordx.begin() + 1;
    };
    auto gety = [&] (int c) {
        return lower_bound(all(coordy), c) - coordy.begin() + 1;
    };

    for (int i = 1; i <= n; ++i) {
        px[i] = getx(px[i]);
        py[i] = gety(py[i]);
        pu[i] = getx(pu[i]);
        pv[i] = gety(pv[i]);

        events[px[i]].push_back(+i);
        events[pu[i]].push_back(-i);
    }

    for (int x = 1; x <= (int) coordx.size(); ++x) {
        for (int i : events[x]) update(py[abs(i)], pv[abs(i)] - 1, i);

        while (int c = mx[1]) {
            seen[c] = true;
            update(py[c], pv[c] - 1, 0);
        }
    }

    int ans = 1;
    for (int i = 1; i <= n; ++i) ans += seen[i];
    cout << ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    #ifdef LOCAL
    freopen("input.txt", "r", stdin);
    // freopen("output.txt", "w", stdout);
    #endif

    int tc = 1;
    // cin >> tc;
    
    while (tc--) {
        process();
    }

    return 0;
}

/*

*/  