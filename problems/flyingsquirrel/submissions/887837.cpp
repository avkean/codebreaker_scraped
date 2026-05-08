#include <bits/stdc++.h>
#include <climits>
using namespace std;
typedef long long int ll;
const ll maxn = 5e5+5;
struct node {
node *left, *right;
ll S, E, M, val, lazy;
node(ll s, ll e) : S(s), E(e), val(0), lazy(0) {
    if(S == E) return;
    M = S+E>>1;
    left = new node(S, M);
    right = new node(M+1, E);
}
void prop(){
    if(lazy == 0) return;
    val += lazy;
    if(left!=nullptr){
        left->lazy += lazy;
        right->lazy += lazy;
    }
    lazy = 0;
}
ll qry(ll l, ll r){
    prop();
    if(l > E || r < S) return LLONG_MAX;
    if(l <= S && E <= r) return val;
    return min(left->qry(l, r),right->qry(l, r));
}


void upd(ll l, ll r, ll v){
    if(l > E || r < S) return;
    if(l <= S && E <= r){
        lazy += v;prop();
        return;
    }
    prop();
    left->upd(l, r, v);right->upd(l, r, v);
    left->prop();right->prop();
    val = min(left->val,right->val);
}
}*seggs = new node(0,maxn);


ll N,D[maxn],H[maxn],W[maxn];
ll cur,des;

priority_queue<pair<ll,ll>,vector<pair<ll,ll>>,greater<pair<ll,ll>>> pq;

int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N;
    for(int i=1;i<=N;i++) cin >> D[i] >> H[i] >> W[i];
    cin >> cur >> des;

    ll ans = 0;
    for(int i=1;i<=N;i++){
        seggs->upd(i,i,H[i]-cur);
        pq.push({W[i],i});

        ll need = 0;
        if(i==N) need = des-cur;
        else need = D[i+1]-D[i]-cur;

        while(need>0){
            if(pq.empty()){
                cout << "-1\n";
                return 0;
            }

            ll idx = pq.top().second;
            ll inc = seggs->qry(idx,i);
            if(inc<=0){
                pq.pop();
                continue;
            }
            inc = min(inc,need);
            ans += pq.top().first*inc;
            cur += inc;
            seggs->upd(idx,i,-inc);
            if(i==N) need = des-cur;
            else need = D[i+1]-D[i]-cur;
        }
        if(i+1<=N){
            cur -= D[i+1]-D[i];
            cur = min(cur,H[i+1]);
        }
    }
    cout << ans << '\n';
}