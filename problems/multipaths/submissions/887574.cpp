#include<bits/stdc++.h>
#define int long long
using namespace std;
vector<vector<int> > n1;
vector<int> sz;
vector<vector<int> > pa;
vector<vector<int> > p;
vector<int> depth;
void dfs(int x ,int p1){
    sz[x] = 1;
    for (int i  =0;i<n1[x].size();i++){
        if (n1[x][i]==p1) continue;
        p[n1[x][i]][0]= x;
        depth[n1[x][i]] = depth[x]+1;
        dfs(n1[x][i],x);
        sz[x]+=sz[n1[x][i]];
    }
}
int ip(int x, int p1){
    for (int i = 19;i>=0;i--){
        if (p1>=(1<<i)){
            x = p[x][i];
            p1-=(1<<i);
        }
    }
    return x;
}
int lca(int x, int y){

    if (depth[x]>depth[y]) swap(x,y);

    y = ip(y,depth[y]-depth[x]);

    if (x==y) return x;
    for (int i =19;i>=0;i--){

        if (p[x][i]!=p[y][i]){
            x = p[x][i];
            y = p[y][i];
        }
    }

    return p[x][0];
}

signed main(){
    int n;
    cin>>n;
    n1.resize(n);
    pa.resize(n);
    sz.resize(n);
    p.resize(n);
    depth.resize(n);
    for (int i = 0;i<n-1;i++){
        int a,b;
        cin>>a>>b;
        a--;b--;
        n1[a].push_back(b);
        n1[b].push_back(a);
    }
  
    for (int i = 0;i<n;i++) {p[i].resize(20);pa[i].resize(20);}
    pa[0][0] = 0;
    depth[0] = 1;
 
    dfs(0,-1);

    p[0][0] = -1;
    for (int i = 0;i<n;i++) {
        if (i!=0) pa[i][0] = ((sz[p[i][0]]-sz[i])*(sz[p[i][0]]-1-sz[i]))/2;}

    for (int i = 1;i<20;i++){
        for (int j = 0;j<n;j++){
            if (p[j][i-1]!=-1) p[j][i] = p[p[j][i-1]][i-1];
            else p[j][i] = -1;
        }
    }
  
    for (int i =1;i<20;i++){
        for (int j = 0;j<n;j++){
            if (p[j][i-1]!=-1) pa[j][i] = pa[j][i-1]+pa[p[j][i-1]][i-1];
            else pa[j][i] = -1;;
        }
    }
 
    int q;
    cin>>q;
    for (int i =0;i<q;i++){
        int a,b;
        cin>>a>>b;
        a--;b--;
		if (a==b) {cout<<0<<endl;continue;}
        int a1 = a;
        int b1 = b;
        int ans = 0;
        int c = lca(a,b);
   
        for (int i = 19;i>=0;i--){



            if (p[a][i]!=-1 and depth[p[a][i]]>depth[c]){
                ans+=pa[a][i];
                a = p[a][i];
            }
            if (p[b][i]!=-1 and depth[p[b][i]]>depth[c]){
                ans+=pa[b][i];
                b = p[b][i];
            }
        }
     
        if (a1==c or b1==c){
            if (a1==c) ans+=(sz[b1]*(sz[b1]-1))/2;
            else ans+=(sz[a1]*(sz[a1]-1))/2;
        }
        else{ans+=(sz[a1]*(sz[a1]-1))/2;
        ans+=(sz[b1]*(sz[b1]-1))/2;
        }
  
        int d=n;
        if (a!=c)  d-=sz[a];
        if (b!=c) d-=sz[b];

        d = (d*(d-1))/2;
        ans+=d;
        cout<<(n*(n-1))/2-ans<<endl;

    }


}
