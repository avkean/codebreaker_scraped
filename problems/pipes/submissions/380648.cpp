#include <bits/stdc++.h>
//#include "bits_stdc++.h"
#define mp make_pair
#define pb push_back
#define lb lower_bound
#define ub upper_bound
using namespace std;
typedef long long ll;
typedef pair<ll, ll> pi;
ll const MAXN = 100002;

vector<ll> adj[MAXN];
vector<ll> par1,par2;
vector<bool> visited;
vector<ll> tin, low;
ll timer;
ll find(vector<ll>& par, ll x)
{
	if (par[x]!=x) {par[x] = find(par, par[x]);}
	return par[x];
}

bool unite(vector<ll>& par, ll a, ll b)
{
	a = find(par, a), b=find(par, b);
	if (a==b) {return false;}
	par[a]= b;
	return true;
}


void dfs(ll v, ll p = -1) 
{
    visited[v] = true;
	bool done = 0;
    tin[v] = low[v] = timer++;
    for (ll to : adj[v]) 
    {
        if (to == p && !done) {done = 1; continue;}
        if (visited[to]) 
        {
            low[v] = min(low[v], tin[to]);
        } 
        else 
        {
            dfs(to, v);
            low[v] = min(low[v], low[to]);
            if (low[to] > tin[v])
            {
				cout << v << ' ' << to << endl;
			}
        }
    }
}


int main()
{
	cin.tie(nullptr);
	cout.tie(nullptr);
	ios::sync_with_stdio(false);
	ll n, e, a, b;
	cin >> n >> e;
	par1.resize(n+1); par2.resize(n+1);
	for (ll i=1; i<=n; ++i)
	{
		par1[i]=i; par2[i]=i;
	}
	for (ll i=0; i<e; ++i)
	{
		cin >> a >> b;
		if (unite(par1, a,b) || unite(par2, a, b))
		{
			adj[a].pb(b);
			adj[b].pb(a);
		}
	}
	timer = 0;
	visited.assign(n+1, false);
	tin.assign(n+1, -1);
	low.assign(n+1, -1);
    for (ll i=1; i<=n; ++i)
    {
		if (!visited[i]) dfs(i);
	}
	
	return 0;
}
