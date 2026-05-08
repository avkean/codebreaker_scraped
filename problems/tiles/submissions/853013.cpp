#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 3e4+5;
const ll maxq = 3e4+5;
const ll MOD = 1e9+7;

char grid[4][maxn];
array<array<ll,8>,8> no;
struct node{
 node *left, *right;
 ll S, E, M;

 array<array<ll,8>,8> val;
 node(ll s, ll e) : S(s), E(e){
     if(S == E){
        for(int a=0;a<8;a++) for(int b=0;b<8;b++){
            if(a&b){
                val[a][b] = 0;
                continue;
            }
            ll tmp = a|b;
            bool can = true;
            for(int bi=0;bi<3;bi++){
                if((1ll<<bi)&tmp) if(grid[bi][S]=='x') can = false;
            }
            if(!can){
                val[a][b] = 0;
                continue;
            }

            val[a][b] = 1;
            for(int h=0;h<2;h++){
                if((1ll<<h)&tmp) continue;
                if((1ll<<(h+1))&tmp) continue;
                if(grid[h][S]=='x' || grid[h+1][S]=='x') continue;
                val[a][b] += 1;
            }
        }
        return;
     }
     M = S+E>>1;
     left = new node(S, M);
     right = new node(M+1, E);
     val = merge(left->val,right->val);
 }
 array<array<ll,8>,8> merge(array<array<ll,8>,8> L,array<array<ll,8>,8> R){
    array<array<ll,8>,8> res;
    for(int i=0;i<8;i++) for(int j=0;j<8;j++) res[i][j] = 0;
    for(int a=0;a<8;a++) for(int b=0;b<8;b++) for(int i=0;i<8;i++){
        res[a][b] += (L[a][i]*R[i][b])%MOD;
        res[a][b] %= MOD;
    }
    return res;
 }
 array<array<ll,8>,8> qry(ll l, ll r){
     if (l > E || r < S){
        return no;
     }
     if(l <= S && E <= r) return val;
     return merge(left->qry(l, r),right->qry(l, r));
 }
 void upd(ll p){
     if(S == E){
        for(int a=0;a<8;a++) for(int b=0;b<8;b++){
            if(a&b){
                val[a][b] = 0;
                continue;
            }
            ll tmp = a|b;
            bool can = true;
            for(int bi=0;bi<3;bi++){
                if((1ll<<bi)&tmp) if(grid[bi][p]=='x') can = false;
            }
            if(!can){
                val[a][b] = 0;
                continue;
            }

            val[a][b] = 1;
            for(int h=0;h<2;h++){
                if((1ll<<h)&tmp) continue;
                if((1ll<<(h+1))&tmp) continue;
                if(grid[h][p]=='x' || grid[h+1][p]=='x') continue;
                val[a][b] += 1;
            }
        }
        return;
     }
     if(p <= M) left->upd(p);
     else right->upd(p);
     val = merge(left->val,right->val);
 }
} *segtree;

ll N,Q;


int main(){
    for(int i=0;i<8;i++) for(int j=0;j<8;j++) no[i][j] = 0;
    for(int i=0;i<8;i++) no[i][i] = 1;

    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N >> Q;
    for(int i=0;i<3;i++) for(int j=1;j<=N;j++) cin >> grid[i][j];
    segtree = new node(1,N);

    while(Q--){
        ll cmd;cin >> cmd;
        if(cmd==1){
            ll x,y;cin >> x >> y;
            grid[x-1][y] = (grid[x-1][y]=='.' ? 'x':'.');
            segtree->upd(y);
        }
        else{
            ll a,b;cin >> a >> b;
            cout << segtree->qry(a,b)[0][0] << '\n';
        }
    }
}