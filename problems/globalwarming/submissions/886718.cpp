#include <bits/stdc++.h>
#define int long long
using namespace std;

struct DSU {
    vector<int> p,sz;
    DSU(int n){
        p.resize(n);
        sz.assign(n,1);
        iota(p.begin(),p.end(),0);
    }
    int find(int x){
        if (p[x] ==x) return x;
		else return p[x]=find(p[x]);
    }
    void unite(int a,int b) {
        a=find(a),b=find(b);
        if (a!=b){
            if (sz[a]<sz[b]) swap(a,b);
            p[b]=a;
            sz[a]+=sz[b];
        }
    }
};

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    int n; cin >> n;
    vector<int> h(n);
    for (int i=0;i<n;i++) cin >> h[i];
    vector<int> idx(n);
    iota(idx.begin(),idx.end(),0);
    sort(idx.begin(),idx.end(),[&](int a,int b){
        return h[a]>h[b];
    });
    DSU dsu(n);
    vector<bool> active(n,false);
    int islands=0,ans=0;
    for (int i=0;i<n;){
        int j=i;
        while (j<n && h[idx[j]]==h[idx[i]]) j++;
        for (int k=i;k<j;k++){
            int x=idx[k];
            active[x]=true;
            islands++;
            if (x>0 && active[x-1]){
                if (dsu.find(x)!=dsu.find(x-1)) {
                    dsu.unite(x,x-1);
                    islands--;
                }
            }
            if (x<n-1 && active[x+1]){
                if (dsu.find(x)!=dsu.find(x+1)){
                    dsu.unite(x,x+1);
                    islands--;
                }
            }
        }
        ans=max(ans,islands);
        i=j;
    }
    cout << ans;
}