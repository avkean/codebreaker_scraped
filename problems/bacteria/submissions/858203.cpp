#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int nx = 5e5+5;
ll n, q, id, aa, bb, k, p, v;
ll a[nx];

struct segment{
    ll sm[4*nx];

    void build(int l, int r, int i){
        if(l==r){
            sm[i] = a[l];
            return;
        }
        ll md = (l+r)/2;
        build(l, md, 2*i);
        build(md+1, r, 2*i+1);
        sm[i] = sm[2*i]+sm[2*i+1];
    }

    void update(int l, int r, int i, int idx, int vl){
        if(l==r){
            sm[i] = vl;
            return;
        }
        ll md = (l+r)/2;
        if(idx<=md) update(l, md, 2*i, idx, vl);
        else update(md+1, r, 2*i+1, idx, vl);
        sm[i] = sm[2*i] + sm[2*i+1];
        return;
    }

    void spray(int l, int r, int ql, int qr, int k, int i){
        if(sm[i]==0) return;
        if(l==r) {
            sm[i] /= k;
            return;
        }
        ll md = (l+r)/2;
        if(ql<=md) spray(l, md, ql, qr, k, 2*i);
        if(qr>md) spray(md+1, r, ql, qr, k, 2*i+1);
        sm[i] = sm[2*i] + sm[2*i+1];
        return;
    }

    ll query(int l, int r, int ql, int qr, int i){
        if(ql<=l && r<=qr) return sm[i];
        ll md = (l+r)/2;
        ll ans = 0;
        if(ql<=md) ans += query(l, md, ql, qr, i*2);
        if(qr>md) ans += query(md+1,r,ql,qr, i*2+1);
        return ans;
    }
} s;

int main(){
    cin.tie(0)->sync_with_stdio(0);
    cin>>n>>q;
    for(int i=1;i<=n;i++) cin>>a[i];
    s.build(1, n, 1);
    for(int i=1;i<=q;i++){
        cin>>id;
        if(id==0){
            cin>>aa>>bb>>k;
            s.spray(1, n, aa+1, bb+1, k, 1);
        }
        else if(id==1){
            cin>>p>>v;
            s.update(1, n, 1, p+1, v);
        }
        else if(id==2){
            cin>>aa>>bb;
            ll answer = s.query(1, n, aa+1, bb+1, 1);
            cout<<answer<<"\n";
        }
    }
}