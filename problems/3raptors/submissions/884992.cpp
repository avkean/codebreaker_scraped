#include <bits/stdc++.h>
#include <climits>
using namespace std;
typedef long long int ll;
const ll maxn = 2e5+5;
struct node{
 node *left, *right;
 ll S, E, M, val;
 node(ll s, ll e) : S(s), E(e){
     if(S == E){
         val = LLONG_MAX;
         return;
     }
     M = S+E>>1;
     left = new node(S, M);
     right = new node(M+1, E);
     val = min(left->val,right->val); //change operation if necessary
 }
 ll qry(ll l, ll r){
     if (l > E || r < S) return LLONG_MAX;
     if(l <= S && E <= r) return val;
     return min(left->qry(l, r),right->qry(l, r)); //change operation if necessary
 }
 void upd(ll p, ll v){
     if(S == E){
         val = v; //change operation if necessary
         return;
     }
     if(p <= M) left->upd(p,v);
     else right->upd(p, v);
     val = min(left->val,right->val); //change operation if necessary
 }
} *seggs = new node(0,maxn*2);

ll N,K,c[maxn];

ll ans = 0;
ll p[maxn],q[maxn];
ll idx[maxn];
deque<ll> mono[maxn*2];

void solve(){
    ll lol1[] = {67,1,-1,0},lol2[] = {67,1,0,-1};
    for(int i=1;i<=N;i++){
        p[i] = p[i-1]+lol1[c[i]];
        q[i] = q[i-1]+lol2[c[i]];
    }
    iota(idx,idx+N+1,0);
    sort(idx,idx+N+1,[](ll a,ll b){
        if(p[a]!=p[b]) return p[a]<p[b];
        return a<b;
    });

    ll offset = N;
    for(int i=0;i<=N+offset;i++){
        mono[i].clear();
        seggs->upd(i,LLONG_MAX);
    }

    for(int y=0,l=0;y<=N;y++){
        while(l<=N && p[idx[y]]-p[idx[l]]>K){
            if(!mono[q[idx[l]]+offset].empty() && mono[q[idx[l]]+offset].front()==l){
                mono[q[idx[l]]+offset].pop_front();
                if(mono[q[idx[l]]+offset].empty()){
                    seggs->upd(q[idx[l]]+offset,LLONG_MAX);
                }
                else{
                    seggs->upd(q[idx[l]]+offset,idx[mono[q[idx[l]]+offset].front()]);
                }
            }
            l++;
        }

        ll curmin = idx[y];
        curmin = min(curmin,seggs->qry(max(q[idx[y]]+offset-K,0ll),q[idx[y]]+offset));
        //for(int i=max(q[idx[y]]+offset-K,0ll);i<=q[idx[y]]+offset;i++){
        //    curmin = min(curmin,seggs[i]);
        //}
        ans = max(ans,idx[y]-curmin);

        while(!mono[q[idx[y]]+offset].empty() && idx[mono[q[idx[y]]+offset].back()]>idx[y]){
            mono[q[idx[y]]+offset].pop_back();
        }
        if(mono[q[idx[y]]+offset].empty()) seggs->upd(q[idx[y]]+offset, idx[y]);
        mono[q[idx[y]]+offset].push_back(y);
    }
}

ll ccur[maxn];
int main() {
    p[0] = q[0] = 0;
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N >> K;
    for(int i=1;i<=N;i++) cin >> ccur[i];

    for(int i=1;i<=N;i++) c[i] = ccur[i];
    solve();
    for(int i=1;i<=N;i++) c[i] = (ccur[i]%3)+1;
    solve();
    for(int i=1;i<=N;i++) c[i] = (((ccur[i]%3)+1)%3)+1;
    solve();
    cout << ans << '\n';
}