#include<bits/stdc++.h>
using namespace std;
vector<int> n1;
struct yay{
    int val;
    int msum;
    int pre;
    int suf;
    yay(int a,int b,int c,int d):
        val(a),msum(b),pre(c),suf(d){}

};
yay hi(yay x, yay y){
    yay hi1(-1e9,-1e9,-1e9,-1e9);
    hi1.val = x.val+y.val;
    hi1.msum = max(x.msum,max(y.msum,x.suf+y.pre));
    hi1.pre = max(x.val+y.pre,x.pre);
    hi1.suf = max(y.val+x.suf,y.suf);
    return hi1;
}
struct node{
    int s,e,m;
    yay a;
    node *l,*r;
    node(int _s, int _e):
        s(_s),e(_e),m((_s+_e)/2),a(-1e9,-1e9,-1e9,-1e9){
            if (s!=e){
            l = new node(s,m);
            r = new node(m+1,e);
            }
        }
    void update(int p, int v){
        if (s==e){
            a.msum = max(0,v);
            a.val = v;
            a.pre = v;
            a.suf = v;
            return;
        }
        if (p>m) r->update(p,v);
        else l->update(p,v);
        a =hi(l->a,r->a);
    }
    yay query(int x, int y){
        if (s>y or e<x){
           yay c(0,0,0,0);
           return c;
        }
        if (s>=x and y>=e) return a;
        return hi(l->query(x,y),r->query(x,y));
    }
    };
signed main(){
    int n,q;
    cin>>n;
    n1.resize(n);
    node *root = new node(0,n-1);
    int c = 0;
    for (int i = 0;i<n;i++){
        cin>>n1[i];
        root->update(i,n1[i]);
    }
    cin>>q;
    cout<<root->query(0,n-1).msum<<"\n";
    for (int i = 0;i<q;i++){
        int x,y;
        cin>>x>>y;
        root->update(x,y);

        cout<<root->query(0,n-1).msum<<"\n";

    }
    return 0;



}
