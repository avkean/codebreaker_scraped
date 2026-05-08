#include <bits/stdc++.h>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/tree_policy.hpp>
//#include "bits_stdc++.h"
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
#define discretize(x) sort(x.begin(), x.end()); x.erase(unique(x.begin(), x.end()), x.end());
using namespace std;
//using namespace __gnu_pbds;
//#define ordered_set tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>
//#define ordered_multiset tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update>
typedef long long ll;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<ll, pi> pii;
ll n, mid = -1, ans = 0;
string s;
ll combi[200005];
vector<ll> fenwick(200005,0);
unordered_map<char, vector<ll> > mapp;
vector<pi> pairs;
ll ps(ll i)
{
	if (i==0) return 0;
	ll sum=0;
	while (i>0)
	{
		sum+=fenwick[i];
		i-=i&(-i);
	}
	return sum;
}
void update(ll i, ll v)
{
	while (i<=n+2)
	{
		fenwick[i]+=v;
		i+=i&(-i);
	}
}


bool compare(pi a, pi b)
{
	return a.f + a.s < b.f + b.s;
}

int main()
{
	cin >> s;
	n = s.size();
	for (ll i=0; i<n; ++i)  mapp[s[i]].pb(i+1);
	for (auto it = mapp.begin(); it!=mapp.end(); ++it)
	{
		vector<ll> & now = (*it).s;
		if ((now.size())%2) 
		{
			if (mid!=-1) {print(-1LL, '\n'); exit(0);}
			else mid = now[(now.size()+1)/2-1];
		}
		for (ll i=0; i<now.size()/2; ++i) pairs.pb(mp(now[i], now[now.size()-1-i]));
	}
	sort(pairs.begin(), pairs.end());
	combi[(n+1)/2 -1] = mid;
	for (ll i=0; i<n/2; ++i)
	{
		combi[i] = pairs[i].f;
		combi[n-i-1] = pairs[i].s;
	}
	for (ll i=0; i<n; ++i)
	{
		ans += ps(n) - ps(combi[i]-1);
		update(combi[i], 1);
	}
	print(ans, '\n');
	return 0;
}
