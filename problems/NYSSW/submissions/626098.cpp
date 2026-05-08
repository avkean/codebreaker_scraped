// Programmer: Shadow1

#include <bits/stdc++.h>
// #include <ext/pb_ds/assoc_container.hpp>
// #include <ext/pb_ds/tree_policy.hpp>
using namespace std;

using ll = long long;
using ld = long double;
using ull = unsigned long long;
using str = string; // yay python!

#define i64 int64_t
#define show(x) cerr << (#x) << " = " << (x) << '\n';
#define output_vector(v) for(auto &x : v){cout << x << ' ';}cout << '\n';
#define output_pairvector(v) for(auto &x : v){cout << x.first << " " << x.second << '\n';}
#define read_vector(v) for(auto &x : v){cin >> x;}
#define vt vector
#define pq priority_queue
#define pb push_back
#define eb emplace_back
#define pii pair<int,int>
#define fir first
#define sec second
#define sz(x) ll(x.size())
#define all(x) x.begin(), x.end()
#define rall(x) x.rbegin(), x.rend()
#define int long long
#define discretize(x) sort(x.begin(), x.end()); x.erase(unique(x.begin(), x.end()), x.end());
// 
// 
vector<int> arr;
struct wavelet_tree { //1 indexed
    int s, e, m;
    wavelet_tree * left, * right;
    vector < int > b;
 
    wavelet_tree(vector < int > vect, int x, int y) {
        s = x, e = y, m = (s + e) / 2;
        if (s == e || vect.empty()) return;
        b.resize(vect.size() + 1, 0);
        vector < int > l, r;
        for (int i = 0; i < vect.size(); ++i) {
            b[i + 1] = b[i];
            if (vect[i] <= m) ++b[i + 1], l.pb(vect[i]);
            else r.pb(vect[i]);
        }
        left = new wavelet_tree(l, s, m);
        right = new wavelet_tree(r, m + 1, e);
}
//kth smallest element in [l, r]
    int kth(int l, int r, int k) { 
        if (l > r) return 0;
        if (s == e) return s;
        if (k <= b[r] - b[l - 1]) return left -> kth(b[l - 1] + 1, b[r], k);
        return right -> kth(l - b[l - 1], r - b[r], k - (b[r] - b[l - 1]));
}
//count of nos in [l, r] Less than or equal to k
    int lte(int l, int r, int k) { 
    if (l > r || k < s) return 0;
        if (e <= k) return r - l + 1;
        return left -> lte(b[l - 1] + 1, b[r], k) + right -> lte(l - b[l - 1], r - b[r], k);
}
//count of nos in [l, r] More than or equal to k
    int mte(int l, int r, int k) {
        if (l > r || k > e) return 0;
        if (k <= s) return r - l + 1;
        return left -> mte(b[l - 1] + 1, b[r], k) + right -> mte(l - b[l - 1], r - b[r], k);
}
// count of nos in [l, r] equal to k
    int count(int l, int r, int k) {
        if (l > r || s > k || e < k) return 0;
        if (s == e) return r - l + 1;
        if (k <= m) return left -> count(b[l - 1] + 1, b[r], k);
        return right -> count(l - b[l - 1], r - b[r], k);
    }
}* wt;

void solve() {
    int n;
    cin >> n;
    vector<int> a(n);
    for(int i=0; i<n; ++i)
        cin >> a[i];
    int q; cin >> q;
    wt = new wavelet_tree(a, 1, n);
    while(q--) {
        int l, r, x;
        cin >> l >> r >> x;
        int cnt = r-l+1 - wt->lte(l, r, l-1) - wt-> mte(l, r, r+1);
        int low = l, high = r;
        if(cnt < x) 
            low = -1;
        else {
            while(low < high) {
                int mid = (low + high) >> 1;
                if(mid-l+1 - wt->lte(l, mid, l-1) - wt->mte(l, mid, r+1) >= x)
                    high = mid;
                else
                    low = mid+1;
            }
        }
        cout << low << '\n';
    }
    
}






// CHECK YOUR OVERFLOWS!!!! 
signed main() {
    // freopen("output.txt", "w", stdout);
    // freopen("input.txt", "r", stdin);
    ios::sync_with_stdio(false);
    cin.tie(NULL); 
    int T = 1;
    // cin >> T;
    for(int tc = 1; tc <= T; ++tc) {
        // cout << "Case #" << tc << ": ";
        solve();
    }

    return 0;
}