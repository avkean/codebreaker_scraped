#include <bits/stdc++.h>
using namespace std;
#define beegspeed ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
#define int long long

struct node{
    int s, e, mid, valf, vals, val, lazyf, lazys;
    node *l, *r;
    node(int s, int e): s(s), e(e), mid((s + e) >> 1),valf(0), vals(0), val(0), lazyf(0), lazys(0), l(NULL), r(NULL){
        if(s != e){
            l = new node(s, mid);
            r = new node(mid + 1, e);
        }
    }
    void prop(){
        if(lazyf != 0){
            valf += lazyf * (e-s+1);
            val += lazyf * vals;
            if(s != e){
                l->lazyf += lazyf;
                r->lazyf += lazyf;
            }
            lazyf = 0;
        }
        if(lazys != 0){
            vals += lazys * (e-s+1);
            val += lazys * valf;
            if(s != e){
                l->lazys += lazys;
                r->lazys += lazys;
            }
            lazys = 0;
        }
    }
    void init(int P, int F, int S){
        if(s == e){
            val = F * S;
            valf = F;
            vals = S;
            return;
        }
        else if(P <= mid) l->init(P, F, S);
        else r->init(P, F, S);
        val = l->val + r->val;
        valf = l->valf + r->valf;
        vals = l->vals + r->vals;
    }
    void updatef(int _s, int _e, int k){
        if(s == _s and e == _e) lazyf += k;
        else if(_e <= mid) l->updatef(_s, _e, k);
        else if(_s > mid) r->updatef(_s, _e, k);
        else l->updatef(_s, mid, k), r->updatef(mid + 1, _e, k);
        if(s != e){
            l->prop(); r->prop();
            val = l->val + r->val;
            valf = l->valf + r->valf;
        }
    }
    void updates(int _s, int _e, int k){
        if(s == _s and e == _e) lazys += k;
        else if(_e <= mid) l->updates(_s, _e, k);
        else if(_s > mid) r->updates(_s, _e, k);
        else l->updates(_s, mid, k), r->updates(mid + 1, _e, k);
        if(s != e){
            l->prop(); r->prop();
            val = l->val + r->val;
            vals = l->vals + r->vals;
        }
    }
    int query(int _s, int _e){
        prop();
        if(s == _s and e == _e) return val;
        if(_e <= mid) return l->query(_s, _e);
        else if(_s > mid) return r->query(_s, _e);
        return l->query(_s, mid) + r->query(mid + 1, _e);
    }
}*root;

int _F[1'000'007], _S[1'000'007];
signed main(){
    beegspeed
    int n, q; cin>>n>>q;
    root = new node(1, n);
    for(int i = 1; i <= n; i++) cin>>_F[i];
    for(int i = 1; i <= n; i++){
        cin>>_S[i];
        root->init(i, _F[i], _S[i]);
    }
    while(q--){
        int que; cin>>que;
        if(que == 1){
            int _L, _R, k; cin>>_L>>_R>>k;
            root->updatef(_L, _R, k);
        }
        if(que == 2){
            int _L, _R, k; cin>>_L>>_R>>k;
            root->updates(_L, _R, k);
        }
        if(que == 3){
            int _L, _R; cin>>_L>>_R;
            cout<<root->query(_L, _R)<<'\n';
        }
    }
}