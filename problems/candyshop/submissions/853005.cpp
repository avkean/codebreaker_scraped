#include <bits/stdc++.h>
using namespace std;
#define int long long
#define vi vector<int>
#define pb push_back
#define rep(i,s,n) for(int i=s;i<=n;i++)
const int N = 2e5 + 5;
vector<vi> child(N);
vector<set<int>> s(N);
vi p(N), depth(N), q(N);
int ans; 

void dfs(int x) {
	s[x].insert(x);
	for(int i : child[x]) {
		dfs(i);
		if((int)s[x].size() < (int)s[i].size()) swap(s[i], s[x]);
		for(int j : s[i]) s[x].insert(j);
	}
	
	
	while(q[x]>0) {
		if(s[x].empty()) break;
		
			ans += *(--s[x].end());
			q[x]--;

		s[x].erase(--s[x].end());
		
	}
}

void solve() {
    int n,m,a,b;
    ans = 0;
    cin>>n>>m>>a>>b;
    rep(i,0,N-1) {
		q[i]=0;
        child[i].clear();
        s[i].clear(); 
    }
    rep(i,1,n-1) {
        cin >> p[i];
        child[p[i]].pb(i);
    }
    rep(i,0,m-1) q[(a*i+b)%n]++;
	dfs(0);
	cout << ans << "\n";    
}
signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int T; cin>>T;
    rep(i,1,T) {
        cout << "Case #" <<i<<": ";
        solve();
    }
    return 0;
}
