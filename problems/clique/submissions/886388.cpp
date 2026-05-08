#include<bits/stdc++.h>
using namespace std;
vector<int> n2;
struct node{
    int s,e,m,val;
    node *l,*r;
    node(int _s,int _e):
        s(_s),e(_e),m((_s+_e)/2),val(0){
            if (s!=e){
                l = new node(s,m);
                r = new node(m+1,e);
            }
        }
    void build(){
        if (s==e) {val = n2[s];return;}
        l->build();
        r->build();
        val = min(l->val,r->val);

    }
    void update(int p,int v){
        if (s==e) {
            val = v;
            return;
        }
        if (p>m) r->update(p,v);
        else l->update(p,v);
        val = min(r->val,l->val);
    }
    int query(int x, int y){

        if (e<x or s>y) return 1e9;
        if (s>=x and    e<=y) {return val;}
        return min(l->query(x,y),r->query(x,y));
    }
};
signed main(){
    int n,c,q;
    cin>>n>>c>>q;
    vector<int> n1;
    n1.resize(n);
    for (int i = 0;i<n;i++) cin>>n1[i];
    vector<int> c1;
    c1.assign(c,-1);

    n2.resize(n);
    for (int i = 0;i<n;i++){
        if (c1[n1[i]]!=-1) n2[i] = i-c1[n1[i]];
        else n2[i] = 1e9;
        c1[n1[i]] = i;
    }


    node *root = new node(0,n-1);
    root->build();
    vector<vector<int> > dead;
    dead.resize(n);
    for (int i = 0;i<n;i++){
        if (n2[i]!=1e9) dead[i-n2[i]].push_back(i);
    }

    vector<pair<pair<int,int>,int> > q1;
    for (int i = 0;i<q;i++){
        int a,b;
        cin>>a>>b;
        q1.push_back(make_pair(make_pair(a,b),i));
    }
    sort(q1.begin(),q1.end());
    vector<int> ans;
    ans.resize(q);
    int c2 = 0;
    for (int i = 0;i<q;i++){
        while (c2!=n and c2<q1[i].first.first){
       
            for (int j = 0;j<dead[c2].size();j++){
                root->update(dead[c2][j],1e9);

            }
            c2++;
        }
      
        int x = root->query(q1[i].first.first,q1[i].first.second);

        if (x!=1e9) ans[q1[i].second] = x;
        else ans[q1[i].second] = -1;

    }
    for (int i = 0;i<q;i++) cout<<ans[i]<<"\n";
    return 0;

}
