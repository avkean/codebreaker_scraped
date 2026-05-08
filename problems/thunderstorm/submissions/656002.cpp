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

const int MAX = 1e6 + 5;
vector<int> ft(MAX);
int n, q;

int ls(int x) { 
    return (x & (-x)); 
}

void update(int l, int r, int v){           // Range update, add v to [l, r]
    r++;                                    // Update the difference at r+1 not r
    for(; l <= n; l += ls(l)) ft[l] += v;   // Add v to the difference at l
    for(; r <= n; r += ls(r)) ft[r] -= v;   // Subtract v to the difference at r+1
}

int query(int p){                           // Point query, returns the element at p
    int sum = 0;
    for(; p; p -= ls(p)) sum += ft[p];
    return sum; 
}

void solve() {
    cin >> n >> q;
    vector<int> a(n+1);
    for(int i=1; i<=n; ++i) {
        cin >> a[i];
        update(i, i, a[i]);
    }
    int ans = 1;
    while(ans < n && a[ans+1] == 1) ans++;
    cout << ans << '\n';
    while(q--) {
        int l, r;
        cin >> l >> r;
        update(l, r, 1);
        while(ans < n) {
            if(query(ans) % 2 == 1 && query(ans+1) % 2 == 0) { // clear
                break;
            }
            ans++;
        }
        cout << ans << '\n';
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