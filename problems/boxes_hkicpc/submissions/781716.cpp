#include <bits/stdc++.h>
using namespace std;

int pre[500005];
int post[500005];

vector<int> adj[500005];
int cur_ord=-1;
void dfs(int n, int p) {
    pre[n]=++cur_ord;
    for (auto i:adj[n]) if (i!=p)dfs(i,n);
    post[n]=cur_ord;
}

signed main() {
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
    int n; cin >> n;
    int par[n+1];
    for (int i = 1; i <= n; i++) {
        int x; cin >> x; 
        par[i]=x;
        adj[i].push_back(x);
        adj[x].push_back(i);
    }
    for (int i = 1; i <= n; i++) {
        if (par[i]==0) dfs(i,0);
    }
    int q; cin >> q;
    while (q--) {
        int m; cin >> m;
        vector<pair<int,int>> a(m); 
        for (int i = 0; i < m; i++) {int x; cin >> x; x;a[i]={pre[x], post[x]};}
        sort(a.begin(), a.end());
        int left=-1,right=-2;
        int ans=0;
        for (int i = 0; i < m; i++) {
            if (a[i].first > right) ans+=right-left+1, left=a[i].first, right=a[i].second;
            else right=max(right,a[i].second);
        }
        ans+=right-left+1;
        cout <<ans << '\n';
    }
}