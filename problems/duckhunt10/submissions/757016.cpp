#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
	ll n;
	cin >> n;
	vector<vector<tuple<ll,ll,ll>>> adj(n);
	vector<multiset<pair<ll,ll>>> slope(n);
	vector<ll> st(n), nd(n), ller(n), lazy(n);
	vector<vector<tuple<ll,ll,ll>>> op(n);
	vector<ll> par(n);
	ll u[n-1], v[n-1];
	for(ll i=0,a,d;i<n-1;i++) {
		cin >> u[i] >> v[i] >> a >> d;
		adj[--u[i]].push_back({--v[i],a,d});
		adj[v[i]].push_back({u[i],a,d});
	}
	auto dfs0 = [&adj,&slope,&st,&nd,&ller,&lazy,&op,&par](auto &dfs0, ll x, ll p) -> void {
		par[x] = p;
		for(auto [i,a,d]: adj[x])
			if(i != p) {
				dfs0(dfs0,i,x);
				lazy[i] += a;
				while(st[i] < -d) {
					auto [pt, delta] = *slope[i].begin();
					ll nwSlope = min(-1LL*d, st[i] + delta);
					ller[i] -= 1LL * pt * (nwSlope - st[i]);
					op[i].push_back({0,pt,delta});
					slope[i].erase(slope[i].begin());
					if(nwSlope == -d) {
						op[i].push_back({1,pt,st[i]+delta-(-d)});
						slope[i].insert({pt,st[i]+delta-(-d)});
					}
					op[i].push_back({2,st[i],-1});
					st[i] = nwSlope;
				}
				while(nd[i] > d) {
					auto [pt, delta] = *--slope[i].end();
					ll nwSlope = max(1LL*d, nd[i] - delta);
					op[i].push_back({0,pt,delta});
					slope[i].erase(--slope[i].end());
					if(nwSlope == d) {
						op[i].push_back({1,pt,d-(nd[i]-delta)});
						slope[i].insert({pt,d-(nd[i]-delta)});
					}
					nd[i] = nwSlope;
					op[i].push_back({3,nd[i],nwSlope});
				}
				ller[x] += ller[i];
				if(slope[i].size() > slope[x].size()) {
					swap(slope[i],slope[x]);
					swap(lazy[i],lazy[x]);
					op[i].push_back({4,-1,-1});
					ller[x] += st[x] * (lazy[x] - lazy[i]);
				} else
					ller[x] += st[i] * (lazy[x] - lazy[i]);
				st[x] += st[i];
				nd[x] += nd[i];
				for(auto [pt, delta]: slope[i]) {
					slope[x].insert({pt+lazy[i]-lazy[x],delta});
					op[i].push_back({5,pt,delta});
				}
			}
		if(slope[x].empty()) {
			st[x] = -1e9;
			nd[x] = 1e9;
			slope[x].insert({0,2e9});
		}
	};
	vector<ll> ans(n);
	auto dfs1 = [&adj,&slope,&st,&nd,&ller,&lazy,&op,&ans](auto &dfs1, ll x, ll p, ll cur) -> void {
		reverse(adj[x].begin(),adj[x].end());
		for(auto [i, a, d]: adj[x])
			if(i != p) {
				reverse(op[i].begin(),op[i].end());
				long long valI = cur;
				for(auto [t, pt, delta]: op[i]) {
					if(t == 5) {
						assert(slope[x].find({pt+lazy[i]-lazy[x],delta}) != slope[x].end());
						slope[x].erase(slope[x].find({pt+lazy[i]-lazy[x],delta}));
					} else if(t == 4) {
						swap(slope[x],slope[i]);
						swap(lazy[x],lazy[i]);
					} else
						break;
				}
				if(valI < slope[i].begin()->first+lazy[i] && st[i] == -d)
					ans[i] = a + valI - (slope[i].begin()->first+lazy[i]);
				else if(valI > (--slope[i].end())->first+lazy[i] && nd[i] == d)
					ans[i] = a + valI - ((--slope[i].end())->first+lazy[i]);
				else
					ans[i] = a;
				valI -= ans[i];
				for(auto [t, pt, orig]: op[i]) {
					if(t == 3)
						nd[i] = pt;
					else if(t == 2)
						st[i] = pt;
					else if(t == 1)
						slope[i].erase(slope[i].find({pt,orig}));
					else if(t == 0)
						slope[i].insert({pt,orig});
				}
				lazy[i] -= a;
				dfs1(dfs1,i,x,valI);
			}
	};
	dfs0(dfs0,0,-1);
	ll val = ller[0], grad = st[0], cur = 0;
	for(auto [pt, delta]: slope[0]) {
		if(grad > 0)
			break;
		val += (pt - cur) * grad;
		grad += delta;
		cur = pt;
	}
	cout << val << "\n";
	dfs1(dfs1,0,-1,cur+lazy[0]);
	for(ll i=0;i<n-1;i++) {
		if(par[v[i]]==u[i])
			swap(u[i],v[i]);
		cout << ans[u[i]] << "\n";
	}
}