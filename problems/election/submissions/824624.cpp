#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
// #pragma GCC optimize("Ofast")
// #pragma GCC target("avx,avx2,fma")
// //#pragma GCC optimization ("O2")
// #pragma GCC optimization ("unroll-loops")
using namespace std;
using namespace __gnu_pbds;

#define int long long
typedef tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update> ordered_set;


#define ld long double
#define ull unsigned long long
#define mp make_pair
#define INF 1000000000000000LL
#define MOD 998244353
#define MOD_PHI 9988440

typedef pair<int, int> pi;
typedef pair<pi, pi> pipi;
typedef pair<int, pipi> ipipi;
typedef pair<int, pi> ipi;
typedef pair<pi, int> pii;
typedef pair<int, char> pic;

int arr[300005];
int dp[300005];
int pref[300005];

struct node{
    int s, e, m;
    int val = (-INF);
    node *l, *r;

    node(int S, int E){
        s = S, e = E, m = (s+e)/2;
        val = (-INF);
        if(s != e){
            l = new node(s, m);
            r = new node(m+1, e);
        }
    }

    void upd(int X, int V){
        if(s == X and e == X){
            val = max(val, V);
            return;
        }
        if(X <= m) l->upd(X, V);
        else r->upd(X, V);
        val = max(l->val, r->val);
    }

    int qry(int S, int E){
		if (S > E) return -INF;
        if(s == S and e == E) return val;
        if(E <= m) return l->qry(S, E);
        else if (S > m) return r->qry(S, E);
        else return max(l->qry(S, m), r->qry(m+1, E));
    }
} *root;

void solve(){
    int n, l;
    cin >> n >> l;
    string st;
    cin >> st;
    if(l > n){cout << 0 << '\n'; return;}
    pref[0] = 0;
    dp[0] = 0;
    for(int i = 1; i <= n; i++){
        arr[i] = (st[i-1] == 'J' ? 1ll : -1ll);
        pref[i] = pref[i-1]+arr[i];
    }

    //cout << "START" << endl;
    root = new node(0, 3*n);


    for(int i = 1; i < l; i++){
        dp[0] = 0;
        //root->upd(pref[i], 0);
    }
    root->upd(pref[0]+n, 0);
    for(int i = l; i < max(n+1, 2*l); i++){
        if(pref[i] > 0) dp[i] = 1;
        else dp[i] = -1;
    }
    root->upd(pref[l]+n, dp[l]);
    for(int i = 2*l; i <= n; i++){
        root->upd(pref[i-l]+n, dp[i-l]);
        int curr = root->qry(pref[i]+n, n+n) - 1;
        //cout << "PRE CURR " << i << " " << curr << " " << pref[i]+n << " " << n+n << " " << root->qry(pref[i]+n, n+n) << endl;
        curr = max(curr, root->qry(n-n, n+pref[i]-1) + 1);
        //cout << "POST CURR " << i << " " << curr << " " << n-n << " " << n+pref[i]-1 << " " <<  root->qry(n-n, n+pref[i]-1) << endl;
        dp[i] = curr;
    }
    //for(int i = 1; i <= n; i++) cout << dp[i] << " ";
    //cout << endl;
    cout << dp[n] << '\n';

}

signed main(){

    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    //memset(dp, -1, sizeof(dp));

    int tc;
    //cin >> tc;
    //int cnt = 1;
    tc = 1;
    
    //int ans = 0;

    
    while (tc--)
    {
        solve();
    }
    //cout << ans << '\n';
}