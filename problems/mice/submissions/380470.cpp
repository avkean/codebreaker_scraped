#include <bits/stdc++.h>
//#include "bits_stdc++.h"
#define f first
#define s second
#define mp make_pair
#define pb push_back
#define lb lower_bound
#define ub upper_bound
using namespace std;
typedef long long ll;
typedef pair<ll, ll> pi;

ll const MAXN = 100005;
vector<ll> cplist;
stack<ll> post;
vector<ll> adj[MAXN], radj[MAXN], sccadj[MAXN];
ll mice[MAXN];
ll dp[MAXN];
bool visited[MAXN], done[MAXN], called[MAXN];
ll cp[MAXN];
void dfs(ll x)
{
	if (visited[x]) return;
	visited[x] = true;
	for (ll u : adj[x])
	{
		dfs(u);
	}
	post.push(x);
}

void scc(ll x, ll p)
{
	done[x] = true;
	if (x!=p) mice[p]+=mice[x];
	cp[x] = p;
	for (ll u: radj[x])
	{
		if (done[u])
		{
			if (cp[u]!=cp[p])
			{
				sccadj[cp[u]].pb(cp[p]);
			}
			continue;
		}
		if (visited[u]) scc(u, p);
	}
	
}
void dfsdp(ll node)
{
	if (called[node]) return;
	called[node] = true;
	ll ret = mice[node];
	ll add = 0;
	for (ll u: sccadj[node])
	{
		dfsdp(cp[u]);
		add=max(add, dp[cp[u]]);
	}
	dp[node] = ret+add;
}

int main()
{
	ll n,e, a, b;
	cin >> n >> e;
	for (ll i=0; i<n; ++i)
	{
		cin >> mice[i];
	}
	for (ll i=0; i<e; ++i)
	{
		cin >> a >> b;
		adj[a].pb(b);
		radj[b].pb(a);
		
	}
	memset(cp, -1, sizeof cp);
	dfs(0);
	while (!post.empty())
	{
		ll x = post.top();
		post.pop();
		if (done[x]) continue;
		scc(x, x);
		//cout << x << endl;
	}
	//for (ll i=0; i<n; ++i) cout << cp[i] << endl;
	dfsdp(cp[0]);
	cout << dp[cp[0]] << endl;
	
	
	return 0;
}
