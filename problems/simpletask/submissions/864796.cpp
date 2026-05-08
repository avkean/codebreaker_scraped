#include<bits/stdc++.h>
using namespace std;

string penguin;
vector<int> f(vector<int> a,vector<int> b){
    vector<int> hi;
    hi.assign(26,0);
     for (int i = 0;i<26;i++) hi[i] = a[i]+b[i];
     return hi;
}
struct node{
    int s,e,m;
    vector<int> hi;
    int lazy;
    node *l,*r;
    node(int _s, int _e):
        s(_s),e(_e),m((_s+_e)/2),hi(),lazy(-1){
            if (s!=e){
                l = new node(s,m);
                r = new node(m+1,e);
                hi.assign(26,0);
            }
            else hi.assign(26,0);
        }
    void update(int penguin1, int x, int y){
        if (x>e or y<s) return;
        if (x<=s and e<=y) {
            hi.assign(26,0);
            hi[penguin1] = e-s+1;
            lazy = penguin1;
            return;
        }
        prop();
        l->update(penguin1,x,y);
        r->update(penguin1,x,y);
        hi = f(l->hi,r->hi);
    }
    vector<int> query(int x, int y){
        if (x>e or y<s){
            vector<int> d;
            d.assign(26,0);
            return d;
        }
        if (x<=s and e<=y) {
            return hi;
        }
        prop();
        return f(l->query(x,y),r->query(x,y));
    }
    void prop(){
        if (lazy==-1 or s==e) return;
        l->hi.assign(26,0);
        l->hi[lazy] = m-s+1;
        l->lazy = lazy;
        r->lazy = lazy;
        r->hi.assign(26,0);
        r->hi[lazy] = e-m;
        lazy = -1;

        return;

    }
};
signed main(){
    int n,q;
    cin>>n>>q;
    cin>>penguin;
    node *root = new node(0,n-1);
    for (int i = 0;i<n;i++) root->update(penguin[i]-97,i,i);
    for (int i = 0;i<q;i++){
        int a,b,c;
        cin>>a>>b>>c;
        vector<int> x = root->query(a-1,b-1);
        if (c==1){
            int c1 = a-1;
            for (int j = 0;j<26;j++) {root->update(j,c1,c1+x[j]-1);
            c1 = c1+x[j];}
        }
        if (c==0){
            int c1 = a-1;
            for (int j = 25;j>=0;j--) {root->update(j,c1,c1+x[j]-1);
            c1 = c1+x[j];}
        }
       
    }
	for (int j = 0;j<n;j++){
        vector<int> x = root->query(j,j);
        for (int k= 0;k<26;k++) if (x[k]==1) {cout<<(char)(k+97);break;}
    }

    return 0;
}
