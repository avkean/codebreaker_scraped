#include<bits/stdc++.h>
#define nl endl
using namespace std;

vector<int> tree[100001];

int dfs(int v, int par, int no){
    vector<int> vec;
    for(int ch : tree[v]){
        if(ch == par or ch == no) continue;

        vec.push_back(dfs(ch, v, no));
    }
    sort(vec.rbegin(), vec.rend());

    int maxi = 0;
    for(int i=0; i<vec.size(); i++){
        maxi = max(maxi, vec[i]+i+1);
    }

    return maxi;
}

vector<int> path;

bool dfs2(int v, int par, int dest){
    path.push_back(v);
    if(v == dest) return true;

    for(int ch : tree[v]){
        if(ch == par) continue;

        if(dfs2(ch, v, dest)) return true;
    }

    path.pop_back();
    return false;
}

signed main(){
    ios_base::sync_with_stdio(0);
    cin.tie(NULL);cout.tie(NULL);

    int n, k, inf1, inf2;
    cin>>n>>k;
    cin>>inf1;
    if(k == 2) cin>>inf2;

    for(int i=0; i<n-1; i++){
        int a, b;
        cin>>a>>b;
        tree[a].push_back(b);
        tree[b].push_back(a);
    }

    if(k == 1){
        cout<<dfs(inf1, 0, 0);
        return 0;
    }

    dfs2(inf1, 0, inf2);

    int lo = 0, hi = path.size()-2;
    while(lo < hi){
        int mid = lo + (hi-lo)/2;
        int u = path[mid], v = path[mid+1];

        if(dfs(inf1, 0, v) < dfs(inf2, 0, u)){
            lo = mid+1;
        }else{
            hi = mid;
        }
    }

    int u = path[lo], v = path[lo+1];
    int ans = dfs(inf1, 0, v);

    if(lo == 0){
        cout<<ans;
        return 0;
    }

    u = path[lo-1], v = path[lo];
    ans = min(ans, dfs(inf2, 0, u));

    cout<<ans;
    return 0;
}