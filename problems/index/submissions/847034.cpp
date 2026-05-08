//Why limit so strict?
//Just let the log pass ToT


#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#include <bits/stdc++.h>
using namespace std;
typedef int ll;
const ll maxn = 2e5+5;

struct perseg_node{
    ll val;
    perseg_node *left,*right;
    perseg_node(): val(0),left(nullptr),right(nullptr){}
    perseg_node(ll v): val(v),left(nullptr),right(nullptr){}
    perseg_node(ll v,perseg_node *l,perseg_node *r): val(v),left(l),right(r){}
};
struct perseg{
    void build(perseg_node *&node,ll l,ll r){
        if(node==nullptr) node = new perseg_node();
        if(l==r) return;
        ll mid = l+r>>1;
        build(node->left,l,mid);
        build(node->right,mid+1,r);
    }
    perseg_node* update(perseg_node* prev,ll l,ll r,ll v,ll idx){
        if(l==r) return new perseg_node(prev->val+v);
        ll mid = l+r>>1;
        perseg_node *new_node = nullptr;
        if(idx<=mid) new_node = new perseg_node(v,update(prev->left,l,mid,v,idx),prev->right);
        else new_node = new perseg_node(v,prev->left,update(prev->right,mid+1,r,v,idx));
        new_node->val = new_node->left->val+new_node->right->val;
        return new_node;
    }
    ll query(perseg_node* nodel,perseg_node* noder,ll S,ll E,ll l,ll r){
        if (l > E || r < S) return 0;
        if(l <= S && E <= r) return noder->val-nodel->val;
        ll mid = S+E>>1;
        return query(nodel->left,noder->left,S,mid,l,r)+query(nodel->right,noder->right,mid+1,E,l,r);
    }


    ll st,ed;
    vector<perseg_node*> ver;
    perseg(ll _st,ll _ed):st(_st),ed(_ed){
        ver.push_back(nullptr);
        build(ver.back(),st,ed);
    };
    void upd(ll idx,ll v){
        ver.push_back(update(ver.back(),st,ed,v,idx));
    }
    ll qry(ll idx1,ll idx2,ll l,ll r){
        return query(ver[idx1],ver[idx2],st,ed,l,r);
    }
};
perseg *seggs;

ll N,Q;
ll p[maxn];

int main() {
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N >> Q;
    for(int i=1;i<=N;i++) cin >> p[i];

    seggs = new perseg(1,N);
    for(int i=1;i<=N;i++) seggs->upd(p[i],1);
    while(Q--){
        ll l,r;cin >> l >> r;
        ll l2=0,r2=r-l+2;
        while(r2-l2>1){
            ll mid = l2+r2>>1;
            if((r-l+1)-seggs->qry(l-1,r,0,mid-1)>=mid) l2 = mid;
            else r2 = mid;
        }
        cout << l2 << '\n';
    }
}
