#include<bits/stdc++.h>
using namespace std;
vector<vector<int> > n1;
vector<int> n2;
vector<int> ans;
vector<set<int> > n3;
void dfs(int x, int p){
    for (int i = 0;i<n1[x].size();i++){
        if (n1[x][i]==p) continue;
        dfs(n1[x][i],x);
        if (n3[x].size()<n3[n1[x][i]].size()) swap(n3[x],n3[n1[x][i]]);
        for (set<int>::iterator it = n3[n1[x][i]].begin();it!=n3[n1[x][i]].end();it++){
            if (n3[x].find(*it)!=n3[x].end()) n2[x] = 1;
            n3[x].insert(*it);
        }
    }
    if (n2[x]==1) {n3[x].clear();ans.push_back(x);}
}
signed main(){
    int n,m;
    cin>>n>>m;
    n1.resize(n);
    n2.assign(n,0);
    n3.resize(n);
    for (int i = 1;i<n;i++){
        int a,b;
        cin>>a>>b;
        a--;b--;
        n1[a].push_back(b);
        n1[b].push_back(a);
    }
    for (int i = 0;i<m;i++){
        int a,b;
        cin>>a>>b;
        a--;b--;
        if (a==b) n2[a] = 1;
        else {n3[a].insert(i);n3[b].insert(i);}

    }
    dfs(0,-1);
    cout<<ans.size()<<"\n";
    for (int i = 0;i<ans.size();i++) cout<<ans[i]+1<<" ";
}