#include <bits/stdc++.h>
//#include "bits_stdc++.h"
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/tree_policy.hpp>
#define endl '\n'
#define f first
#define s second
#define pb push_back
#define mp make_pair
#define lb lower_bound
#define ub upper_bound
#define input(x) scanf("%lld", &x);
#define input2(x, y) scanf("%lld%lld", &x, &y);
#define input3(x, y, z) scanf("%lld%lld%lld", &x, &y, &z);
#define input4(x, y, z, a) scanf("%lld%lld%lld%lld", &x, &y, &z, &a);
#define print(x, y) printf("%lld%c", x, y);
#define show(x) cerr << #x << " is " << x << endl;
#define show2(x,y) cerr << #x << " is " << x << " " << #y << " is " << y << endl;
#define show3(x,y,z) cerr << #x << " is " << x << " " << #y << " is " << y << " " << #z << " is " << z << endl;
#define show4(x,y,z, a) cerr << #x << " is " << x << " " << #y << " is " << y << " " << #z << " is " << z << " " << #a << " is " << a << endl;
#define all(x) x.begin(), x.end()
#define discretize(x) sort(x.begin(), x.end()); x.erase(unique(x.begin(), x.end()), x.end());
#define FOR(i, x, n) for (ll i =x; i<=n; ++i) 
#define RFOR(i, x, n) for (ll i =x; i>=n; --i) 
using namespace std;
mt19937 rng(chrono::system_clock::now().time_since_epoch().count());
//using namespace __gnu_pbds;
//#define ordered_set tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>
//#define ordered_multiset tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update>
typedef long long ll;
typedef __int128 ull;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<pi, ll> pii;
typedef pair<pi, pi> piii;



struct node
{
	ll cnt;
	node * adj[30] = {nullptr};
	node() {cnt = 0;}
	node * insert(string & x, ll idx = 0)
	{
		if (idx == x.length()) {cnt++; return this;}
		ll c = x[idx]-'a';
		if (adj[c] == nullptr) adj[c] = new node();
		return adj[c]->insert(x, idx+1);
		
	}
	ll dfs()
	{
		ll ret = 0;
		for (ll i=0; i<26; ++i) if (adj[i]!=nullptr) 
		{
			ret += adj[i]->dfs();
			cnt += adj[i]->cnt;
		}
		ret += cnt*(cnt-1)/2;
		return ret;
		
	}
	
	
}*nxt[300005];

int main()
{
	ll n;
	input(n);
	nxt[0] = new node();
	for (ll i=1; i<=n; ++i)
	{
		ll idx;
		string add;
		cin >> idx >> add;
		nxt[i] = nxt[idx]->insert(add);
	}
	print(nxt[0]->dfs() - n*(n-1)/2, '\n');
	
	return 0;
}

