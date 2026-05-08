#include <bits/stdc++.h>
//#include "bits_stdc++.h"
#define mp make_pair
#define pb push_back
#define lb lower_bound
#define ub upper_bound
using namespace std;
typedef long long ll;
typedef pair<ll, ll> pi;

ll n, m, u, v;
vector<ll> a;
vector<vector<ll> > adj;
vector<ll> dp0, dp1;
// dp0 -> 0median
// dp1 -> +1 median
vector<ll> visited;
void dfs(ll p, ll node)
{
	//cout << "running " << node << endl;
	dp0[node]=-1e10;
	dp1[node]=-1e10;
	visited[node]=true;
	ll k=1;
	ll ans = 0;
	vector<ll> change;
	for (ll x: adj[node])
	{
		if (visited[x]) continue;
		dfs(node, x);
		k++;
		ans+=dp0[x];
		change.pb(dp1[x]-dp0[x]);
	}

	sort(change.begin(), change.end(), greater<ll>());
	if (p==0)
	{
		k--;
		ll median = k/2+1;
		for (ll i=0; i<median; ++i) ans += change[i];
		dp0[node] = ans;
		return;
	}
	if (k>2)
	{
		ll median = k/2+1;
		ll totalchange = 0;
		for (ll i=0; i<median; ++i) totalchange+=change[i];
		// if edge to parent is a[p]

		if (a[p]<=a[node])
		{
			//cout << "yes " << node << endl;
			dp1[node]=max(dp1[node], ans+totalchange-change[median-1]+a[p]);
			dp0[node]=max(dp0[node], ans+totalchange-change[median-1]+a[p]);
			//cout << "yes " << node <<  ' '<< dp1[node] << endl;
			
		}
		else
		{
			dp1[node] = max(dp1[node], ans+totalchange+a[p]);
			dp0[node] = max(dp0[node], ans+totalchange+a[p]);
		}

		// is a[node]

			
		if (a[node]<=a[p])
		{
			dp1[node] = max(dp1[node], ans+totalchange-change[median-1]+a[node]);
			dp0[node] = max(dp0[node], ans+totalchange-change[median-1]+a[node]);
		}
		else
		{
			dp0[node] = max(dp0[node], ans+totalchange-change[median-1]+a[node]);
		}

		// is m
		ll nowchange = totalchange;
		if (m<=a[node]) nowchange-=change[median-1];
		if (m<=a[p])
		{
			dp1[node] = max(dp1[node], ans+nowchange+m);
			dp0[node] = max(dp0[node], ans+nowchange+m);
		}
		else
		{
			dp0[node] = max(dp0[node], ans+nowchange+m);
		}


	}
	else
	{
		for (ll i=0; i<change.size(); ++i) ans+=change[i];
		dp0[node] = ans + a[node];
		dp1[node] = ans+ min(a[p], a[node]);

	}

		
	
	//cout << "for node " << node << ' ' << dp0[node] << ' ' << dp1[node] << endl;
		
}
int main()
{
	cin >> n >> m;
	a.resize(n+1);
	a[0] = 0;
	adj.resize(n+1);
	dp0.resize(n+1);
	dp1.resize(n+1);
	visited.assign(n+1, false);
	for (ll i=1; i<=n; ++i) cin >> a[i];
	for (ll i=0; i<n-1; ++i)
	{
		cin >> u >> v;
		adj[u].pb(v);
		adj[v].pb(u);
	}
	dfs(0, 1);
	cout << dp0[1] << endl;
	//for (ll i=1; i<=n; ++i)
	//{
		//cout << dp0[i] << ' ' << dp1[i] << endl;
	//}
	
	
	return 0;
}