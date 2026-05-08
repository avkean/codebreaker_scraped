// Thanks to chatgpt i dont fk need to rewrite sgtree iteratively
// setter is sadist
#include <bits/stdc++.h>
//#include "includeall.h"
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/tree_policy.hpp>
#define endl '\n'
#define f first
#define s second
#define pb push_back
#define mp make_pair
#define lb lower_bound
#define ub upper_bound
#define input(x) scanf("%lld", &x);
#define input2(x, y) scanf("%lld%lld", &x, &y);
#define input3(x, y, z) scanf("%lld%lld%lld", &x, &y, &z);
#define input4(x, y, z, a) scanf("%lld%lld%lld%lld", &x, &y, &z, &a);
#define print(x, y) printf("%lld%c", x, y);
#define show(x) cerr << #x << " is " << x << endl;
#define show2(x,y) cerr << #x << " is " << x << " " << #y << " is " << y << endl;
#define show3(x,y,z) cerr << #x << " is " << x << " " << #y << " is " << y << " " << #z << " is " << z << endl;
#define all(x) x.begin(), x.end()
#define discretize(x) sort(x.begin(), x.end()); x.erase(unique(x.begin(), x.end()), x.end());
#define FOR(i, x, n) for (ll i = x; i <= n; ++i) 
#define RFOR(i, x, n) for (ll i = x; i >= n; --i) 

using namespace std;
mt19937_64 rnd(chrono::steady_clock::now().time_since_epoch().count());
//using namespace __gnu_pbds;
//#define ordered_set tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>
//#define ordered_multiset tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update>

typedef long long ll;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<pi, ll> pii;
typedef pair<pi, pi> piii;

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

//////////////////////////////////////////////////////
// Iterative Segment Tree for Range Minimum Queries //
//////////////////////////////////////////////////////
struct segTreeMin {
    int size_;
    vector<int> seg;

    // Build so that size_ is the next power of two >= n
    void init(int n) {
        size_ = 1;
        while (size_ < n) size_ <<= 1;
        seg.assign(2 * size_, 0);
    }

    // Update position pos (1-based) to val
    void update(int pos, int val) {
        // shift to 0-based leaf index
        pos += size_ - 1;
        seg[pos] = val;
        // move upward, updating parents
        pos >>= 1;
        while (pos >= 1) {
            seg[pos] = min(seg[pos << 1], seg[pos << 1 | 1]);
            pos >>= 1;
        }
    }

    // Query the minimum in interval [l, r] (1-based inclusive)
    int query(int l, int r) {
        // shift to 0-based indices
        l += (size_ - 1);
        r += (size_ - 1);
        int res = INT_MAX;
        while (l <= r) {
            if ((l & 1) == 1) res = min(res, seg[l++]);
            if ((r & 1) == 0) res = min(res, seg[r--]);
            l >>= 1;
            r >>= 1;
        }
        return res;
    }
};

//////////////////////////////////////////////////////
// Iterative Segment Tree for Range Maximum Queries //
//////////////////////////////////////////////////////
struct segTreeMax {
    int size_;
    vector<int> seg;

    void init(int n) {
        size_ = 1;
        while (size_ < n) size_ <<= 1;
        seg.assign(2 * size_, 0);
    }

    // Update position pos (1-based) to val
    void update(int pos, int val) {
        pos += size_ - 1;
        seg[pos] = val;
        pos >>= 1;
        while (pos >= 1) {
            seg[pos] = max(seg[pos << 1], seg[pos << 1 | 1]);
            pos >>= 1;
        }
    }

    // Query the maximum in interval [l, r] (1-based inclusive)
    int query(int l, int r) {
        l += (size_ - 1);
        r += (size_ - 1);
        int res = 0;  // or -∞ if you need negative values
        while (l <= r) {
            if ((l & 1) == 1) res = max(res, seg[l++]);
            if ((r & 1) == 0) res = max(res, seg[r--]);
            l >>= 1;
            r >>= 1;
        }
        return res;
    }
};

// We'll store up to 17 layers of these trees
segTreeMin minn[17];
segTreeMax maxx[17];

//////////////////////////////////////////////////////
// Main
//////////////////////////////////////////////////////
int main() {
    cin.tie(nullptr);
    cout.tie(nullptr);
    ios::sync_with_stdio(false);

    ll n, k, m, q;
    cin >> n >> k;
    cin >> m;

    vector<pi> train(m);
    for (ll i = 0; i < m; ++i) {
        cin >> train[i].f >> train[i].s;
    }

    // Sort by train[i].f (the first element)
    sort(all(train));

    //////////////////////////////////////////////////////
    // Build maxx[0]: for each i, we store the maximum
    // of i and the largest 's' from train[] that fits
    // the condition (f <= i and f + k > i).
    //////////////////////////////////////////////////////
    multiset<ll> ss;
    ll idx1 = 0, idx2 = 0;
    maxx[0].init(n);

    for (ll i = 1; i <= n; ++i) {
        while (idx2 < m && train[idx2].f <= i) {
            ss.insert(train[idx2].s);
            idx2++;
        }
        while (idx1 < idx2 && train[idx1].f + k <= i) {
            // remove that s from the multiset
            ss.erase(ss.find(train[idx1].s));
            idx1++;
        }
        if (!ss.empty()) {
            // the maximum 's' in ss or i
            ll val = max((ll)i, *(--ss.end()));
            maxx[0].update(i, val);
        } else {
            maxx[0].update(i, i);
        }
    }

    //////////////////////////////////////////////////////
    // Build minn[0]: for each i (going backward),
    // we store the minimum of i and the smallest 's'
    // from train[] that fits (f >= i and f - k < i).
    //////////////////////////////////////////////////////
    idx1 = m - 1;
    idx2 = m - 1;
    ss.clear();
    minn[0].init(n);

    for (ll i = n; i >= 1; --i) {
        while (idx2 >= 0 && train[idx2].f >= i) {
            ss.insert(train[idx2].s);
            idx2--;
        }
        while (idx1 > idx2 && train[idx1].f - k >= i) {
            ss.erase(ss.find(train[idx1].s));
            idx1--;
        }
        if (!ss.empty()) {
            ll val = min((ll)i, *(ss.begin()));
            minn[0].update(i, val);
        } else {
            minn[0].update(i, i);
        }
    }

    //////////////////////////////////////////////////////
    // Build the 2^k decomposition for quick jumps
    //////////////////////////////////////////////////////
    for (ll p = 1; p < 17; ++p) {
        minn[p].init(n);
        maxx[p].init(n);

        for (ll i = 1; i <= n; ++i) {
            // Get L, R from the previous level (p - 1)
            ll l = minn[p - 1].query(i, i);
            ll r = maxx[p - 1].query(i, i);

            // Jump from [l, r] again in the p-1 table
            ll newl = minn[p - 1].query(l, r);
            ll newr = maxx[p - 1].query(l, r);

            // Store those results in the current level
            minn[p].update(i, newl);
            maxx[p].update(i, newr);
        }
    }

    //////////////////////////////////////////////////////
    // Process Queries
    //////////////////////////////////////////////////////
    cin >> q;
    while (q--) {
        ll s, t;
        cin >> s >> t;

        ll l = s, r = s;
        ll ans = 0;
        // We'll try from the largest jump (2^16) downward
        for (ll p = 16; p >= 0; --p) {
            ll newl = minn[p].query(l, r);
            ll newr = maxx[p].query(l, r);

            // If [newl, newr] doesn't contain t,
            // we can jump there and increase ans
            if (newl > t || newr < t) {
                ans += (1LL << p);
                l = newl;
                r = newr;
            }
        }
        // Finally, check 1-step (p=0) 
        ll newl = minn[0].query(l, r);
        ll newr = maxx[0].query(l, r);

        // If we still cannot reach t
        if (newl > t || newr < t) {
            cout << -1 << endl;
        } else {
            // Otherwise we needed ans + 1 steps
            cout << ans + 1 << endl;
        }
    }

    return 0;
}