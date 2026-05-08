#include <bits/stdc++.h>
using namespace std;
#define int long long
#define rep(i,s,n) for(int i=s;i<=n;i++)
#define vi vector<int>
#define pb push_back
#define pii pair<int,int>
#define eb emplace_back
#define fi first
#define se second
#define tup pair<int, pii>


signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n,m;
    cin>>n>>m;
    vi a(n+1), b(n+1), d(n+1, 0);
    rep(i,1,n) cin>>a[i];
    rep(i,1,n) cin>>b[i];
    vector<pii> op(m);
    vector<vi> v(n+1);
    rep(i,0,m-1) {
		cin>>op[i].fi>>op[i].se;
		v[op[i].fi].pb(i);
		v[op[i].se].pb(i);
	}
    int pa = 0, pb = 0;
    set<int> s;
    queue<int> q;
    rep(i,1,n) {
		pa+=a[i]; pb+=b[i];
		d[i] = pa-pb;
		if(d[i]!=0) s.insert(i);
		else q.push(i);
	}
	vector<bool> used(m, 0);
	
	while(!q.empty()) {
		int i = q.front(); q.pop();
		for(int idx : v[i]) {
			int l = op[idx].fi, r=op[idx].se;
			if(used[idx]) continue;
			if(!s.count(l-1) && !s.count(r)) {
				auto it = s.lower_bound(l);
				while(it!=s.end()&&*it<=r) {
					q.push(*it);
					it = s.erase(it);
				}
				used[idx] = 1;
			}
		}		
	}
	cout << (s.empty() ? "YES" : "NO");
    return 0;
}

