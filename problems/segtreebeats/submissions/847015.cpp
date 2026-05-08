#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 5e5+5;
struct node{
 node *left, *right;
 ll S, E, M, val, lazy = LLONG_MIN,lazyadd = 0;
 ll max1, max2, maxc;
 ll min1, min2, minc;
 node(ll s, ll e) : S(s), E(e){
     if(S == E){
         val = max1 = min1 = 0;
         maxc = minc = 1;
         max2 = LLONG_MIN;
         min2 = LLONG_MAX;
         return;
     }
     M = S+E>>1;
     left = new node(S, M);
     right = new node(M+1, E);
     merge();
 }
 ll qry(ll l, ll r){
     if (l > E || r < S) return 0;
     if(l <= S && E <= r) return val;
     push();
     return left->qry(l, r) + right->qry(l, r);
 }
 void merge(){
    val = left->val+right->val;
    //chmin
    if(left->max1==right->max1){
        max1 = left->max1;
        max2 = max(left->max2,right->max2);
        maxc = left->maxc+right->maxc;
    }
    else if(left->max1>right->max1){
        max1 = left->max1;
        max2 = max(left->max2,right->max1);
        maxc = left->maxc;
    }
    else if(left->max1<right->max1){
        max1 = right->max1;
        max2 = max(left->max1,right->max2);
        maxc = right->maxc;
    }
    //chmax
    if(left->min1==right->min1){
        min1 = left->min1;
        min2 = min(left->min2,right->min2);
        minc = left->minc+right->minc;
    }
    else if(left->min1<right->min1){
        min1 = left->min1;
        min2 = min(left->min2,right->min1);
        minc = left->minc;
    }
    else if(left->min1>right->min1){
        min1 = right->min1;
        min2 = min(left->min1,right->min2);
        minc = right->minc;
    }
 }
 void push_add(){
    if(lazyadd==0) return;
    if(S!=E){
        left->lazyadd += lazyadd;
        right->lazyadd += lazyadd;
    }
    val += (E-S+1)*lazyadd;
    max1 += lazyadd;
    if(max2!=LLONG_MIN) max2 += lazyadd;
    min1 += lazyadd;
    if(min2!=LLONG_MAX) min2 += lazyadd;
    lazyadd = 0;
 }
 void push_set(){
    if(lazy==LLONG_MIN) return;
    if(S!=E){
        left->lazy = lazy;
        right->lazy = lazy;
        left->lazyadd = right->lazyadd = 0;
    }
    val = (E-S+1)*lazy;
    max1 = min1 = lazy;
    maxc = minc = E-S+1;
    max2 = LLONG_MIN;
    min2 = LLONG_MAX;
    lazy = LLONG_MIN;
 }
 void push_max(ll v){ //chmin
    if(v>=max1) return;
    val -= max1*maxc;
    max1 = v;
    val += max1*maxc;
    if(S==E) min1 = max1;
    else{
        if(v<=min1) min1 = v;
        else if(v<min2) min2 = v;
    }
 }
 void push_min(ll v){ //chmax
    if(v<=min1) return;
    val -= min1*minc;
    min1 = v;
    val += min1*minc;
    if(S==E) max1 = min1;
    else{
        if(v>=max1) max1 = v;
        else if(v>max2) max2 = v;
    }
 }
 void push(){
    push_set();
    push_add();
    if(S==E) return;
    left->push_set();
    right->push_set();
    left->push_add();
    right->push_add();
    left->push_max(max1);
    right->push_max(max1);
    left->push_min(min1);
    right->push_min(min1);
 }
 void upd_add(ll l,ll r,ll v){
    if (l > E || r < S) return;
    if(l<=S && E<=r){
        lazyadd += v;
        push();
        return;
    }
    push();
    left->upd_add(l,r,v);right->upd_add(l,r,v);
    left->push();right->push();
    merge();
 }
 void upd_set(ll l,ll r,ll v){
    if (l > E || r < S) return;
    if(l<=S && E<=r){
        lazy = v;
        lazyadd = 0;
        push();
        return;
    }
    push();
    left->upd_set(l,r,v);right->upd_set(l,r,v);
    left->push();right->push();
    merge();
 }
 void upd_chmin(ll l,ll r,ll v){
     if (l > E || r < S || max1<=v) return;
     if(l<=S && E<=r && max2<v){
        push_max(v);
        return;
     }
     push();
     left->upd_chmin(l,r,v);right->upd_chmin(l,r,v);
     left->push();right->push();
     merge();
 }
 void upd_chmax(ll l,ll r,ll v){
    if (l > E || r < S || v<=min1) return;
    if(l<=S && E<=r && v<min2){
        push_min(v);
        return;
    }
    push();
    left->upd_chmax(l,r,v);right->upd_chmax(l,r,v);
    left->push();right->push();
    merge();
 }
} *srutalbeggs = new node(1,maxn);

ll N,Q,a[maxn];

int main() {
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N >> Q;
    for(int i=1;i<=N;i++) cin >> a[i];
    for(int i=1;i<=N;i++) srutalbeggs->upd_set(i,i,a[i]);
    while(Q--){
        ll cmd;cin >> cmd;
        if(cmd==1){
            ll l,r,v;cin >> l >> r >> v;
            srutalbeggs->upd_chmin(l,r,v);
        }
        else{
            ll l,r;cin >> l >> r;
            cout << srutalbeggs->qry(l,r) << '\n';
        }
    }
}
