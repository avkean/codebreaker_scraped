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
//#define INF 10000000
#define MOD 998244353
#define MOD_PHI 9988440

typedef pair<int, int> pi;
typedef pair<pi, pi> pipi;
typedef pair<int, pipi> ipipi;
typedef pair<int, pi> ipi;
typedef pair<pi, int> pii;
typedef pair<int, char> pic;


struct node{
    int s, e, m;
    int val = 0, lazy = 0;
    bool rst = false;
    node *l, *r;

    node(int S, int E){
        s = S;
        e = E;
        m = (s+e)/2;
        if(s!=e){
            l = new node(s, m);
            r = new node(m+1, e);
        }
    }

    void prop(){
        if(s != e){
            if(rst){
                //cout << "YEAAA" << endl;
                l->rst = true;
                r->rst = true;
                rst = false;
                l->lazy = 0;
                r->lazy = 0;
                l->val = 0;
                r->val = 0;
            }
            l->val += lazy;
            l->lazy += lazy;
            r->val += lazy;
            r->lazy += lazy;
            lazy = 0;
        }
    }

    void upd(int S, int E, int V){
        if(s == S and e == E){
            val += V;
            lazy += V;
            return;
        }
        prop();
        if(E <= m) l->upd(S, E, V);
        else if (S > m) r->upd(S, E, V);
        else{
            l->upd(S, m, V);
            r->upd(m+1, E, V);
        }
        val = min(l->val, r->val);
    }

    int qry(int S, int E){
        prop();
        if(s == S and e == E) return val;
        if(E <= m) return l->qry(S, E);
        else if (S > m) return r->qry(S, E);
        else{
            return min(l->qry(S, m), r->qry(m+1, E));
        }
    }

    void trig_rst(){
        val = 0;
        lazy = 0;
        rst = true;
    }
} *root;

int dp[105][35005];
int last[35005];
int arr[35005];


void solve(){
    int n, k;
    cin >> n >> k;
    for(int i = 1; i <= n; i++) cin >> arr[i];
    root = new node(0, n);
    for(int j = 1; j <= n; j++) dp[0][j] = INF;
    dp[0][0] = 0;

    for(int i = 1; i <= k; i++){
        if(i > 1) root->trig_rst();
        memset(last, -1, sizeof(last));
        for(int j = 0; j <= n; j++) root->upd(j, j, dp[i-1][j]);
        for(int j = 1; j <= n; j++){
            int curr_val = arr[j];
            if(last[curr_val] != -1){
                root->upd(0, last[curr_val]-1, j-last[curr_val]);
            }
            last[curr_val] = j;
            dp[i][j] = root->qry(0, j-1);
        }
    }


    // for(int i = 1; i <= k; i++){
    //     for(int j = 1; j <= n; j++){
    //         cout << "dp[" << i << "][" << j << "] = " << dp[i][j] << " ";
    //     }
    //     cout << endl;
    // }
    cout << dp[k][n] << '\n';

}

signed main(){

    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    //memset(dp, 0, sizeof(dp));
    //memset(f, 0, sizeof(f));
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