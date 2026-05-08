#include <bits/stdc++.h>
using namespace std;
vector<int> depth;
vector<vector<int> > n1;
vector<vector<int> > pa;
vector<int> n3;
vector<int> D;
int e1,e2;
int de=0;
void ddfs(int x,int p, int d){
    if (d>de){
        e1 = x;
        de = d;
    }
    for (int i = 0;i<n1[x].size();i++){
        if (n1[x][i]==p) continue;
        ddfs(n1[x][i],x,d+1);
    }
}
void dddfs(int x,int p, int d){
    if (d>de){
        e2 = x;
        de = d;

    }
    for (int i = 0;i<n1[x].size();i++){
        if (n1[x][i]==p) continue;
        dddfs(n1[x][i],x,d+1);
    }
}
void diameter(){
    ddfs(0,-1,0);
	de = 0;
    dddfs(e1,-1,0);
}
void dfs(int x ,int p){
    for (int i = 0;i<n1[x].size();i++){
        if (n1[x][i]==p) continue;
        depth[n1[x][i]] = depth[x]+1;
        pa[n1[x][i]][0] = x;
		dfs(n1[x][i],x);
        n3[x] = max(n3[x],n3[n1[x][i]]);

    }
    if (n1[x].size()==1 and p!=-1) n3[x] = depth[x];
}
int lca(int x, int y){
    if (depth[x]<depth[y]) swap(x,y);
    for (int i = 19;i>=0;i--){
        if (pa[x][i]!=-1 and depth[pa[x][i]]>=depth[y]) {x = pa[x][i];}
    }
    if (x==y) return x;
    for (int i = 19;i>=0;i--){
        if (pa[x][i]!=-1 and pa[y][i]!=-1 and pa[x][i]!=pa[y][i]){
            x = pa[x][i];
            y = pa[y][i];
        }
    }
    return pa[x][0];
}
int par(int x, int t){
    for (int i = 19;i>=0;i--){

        if ((1<<i)<=t){
            x = pa[x][i];
            if (x==-1) return -1;
            t = t-(1<<i);
        }
    }
    return x;
}
int d(int x){
    if (D[x]==1) {return 0;}
    int a = 1;
    int b = 1e5;
    while (b>a){
        int x1 = (a+b)/2;
        int x2 = par(x,x1);
        if (x2==-1 or D[x2]==1) b = x1;
        else a = x1+1;
    }

    return b;
}
signed main(){
    int n,q;
    cin>>n>>q;
    n1.resize(n);
    for (int i = 0;i<n-1;i++){
        int a,b;
        cin>>a>>b;
        a--;b--;
        n1[a].push_back(b);
        n1[b].push_back(a);
    }
    n3.assign(n,0);
    D.assign(n,0);
    depth.resize(n);
    pa.resize(n);
    diameter();

    depth[e1] = 0;

    for (int i =0;i<n;i++) pa[i].assign(20,-1);
    dfs(e1,-1);
    for (int i = 1;i<20;i++){
        for (int j = 0;j<n;j++){
            if (pa[j][i-1]!=-1) pa[j][i] = pa[pa[j][i-1]][i-1];
        }
    }
    int c = e2;
    while (c!=e1){
        D[c] = 1;
        c = pa[c][0];

    }

    D[e1] = 1;
    for (int i = 0;i<q;i++){
        int a,b;
        cin>>a>>b;
        a--;b--;
		if (a==b) {
			cout<<0<<"\n";
			continue;
		}
        int dj = d(b);
        int dt = d(a);
        int DJ = par(b,dj);
        int DT = par(a,dt);

        if (dj<abs(depth[DT]-depth[DJ])+dt){

            int target;
            if (dj+abs(depth[DT]-depth[DJ])<dt){
                if (abs(depth[DT]-depth[e1])>abs(depth[DT]-depth[e2])){
                    target = 1;
                }
                else target = 2;
            }
            else{
                if (depth[DT]>depth[DJ]) target = 1;
                else target = 2;
            }
            if (target==1){
                cout<<dt+abs(depth[DT]-depth[e1])<<"\n";
            }
            else {
                cout<<dt+abs(depth[DT]-depth[e2])<<"\n";
            }
        }
        else{
                int d = depth[a]+depth[b]-2*depth[lca(a,b)];
                d = (d-1)/2;
                int J = par(b,d);
            if (DT==DJ){

                cout<<n3[J]+depth[a]-2*depth[lca(J,a)]<<"\n";
            }
            else{

                cout<<n3[J]+dt-depth[DJ]+abs(depth[DJ]-depth[DT])<<"\n";
            }
        }

    }
    return 0;


}

