
//You meat bun monster

#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 1e5+5;
const ll MOD = 998244353;
struct node{
 node *left, *right;
 ll S, E, M, val;
 node(ll s, ll e) : S(s), E(e){
     if(S == E){
         val = 0;
         return;
     }
     M = S+E>>1;
     left = new node(S, M);
     right = new node(M+1, E);
     val = left->val + right->val;
 }
 ll qry(ll l, ll r){
     if (l > E || r < S) return 0;
     if(l <= S && E <= r) return val;
     return (left->qry(l, r) + right->qry(l, r))%MOD;
 }
 void upd(ll p, ll v){
     if(S == E){
        v = ((v%MOD)+MOD)%MOD;
         val += v;
         val %= MOD;
         return;
     }
     if(p <= M) left->upd(p,v);
     else right->upd(p, v);
     val = (left->val + right->val)%MOD;
 }
} *seggs = new node(0,maxn);

ll N,a[maxn];
vector<ll> dis;
ll prevdp[maxn],dp[maxn];
int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N;
    for(int i=0;i<N;i++) cin >> a[i];

    dis.push_back(0);
    for(int i=0;i<N;i++) dis.push_back(a[i]);
    sort(dis.begin(),dis.end());
    dis.resize(unique(dis.begin(),dis.end())-dis.begin());
    for(int i=0;i<N;i++) a[i] = lower_bound(dis.begin(),dis.end(),a[i])-dis.begin();
    for(int i=0;i<N;i++) prevdp[i] = 1;

    for(int nino=1;nino<5;nino++){
        for(int i=0;i<N;i++){
            dp[i] = seggs->qry(0,a[i]-1);
            seggs->upd(a[i],prevdp[i]);
        }
        for(int i=0;i<N;i++) seggs->upd(a[i],-prevdp[i]);
        for(int i=0;i<N;i++) prevdp[i] = dp[i];
    }
    ll ans = 0;
    for(int i=0;i<N;i++){
        ans += dp[i];
        ans %= MOD;
    }
    cout << ans << '\n';
}