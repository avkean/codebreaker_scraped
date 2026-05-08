#include <bits/stdc++.h>
//#include "includeall.h"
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
#define all(x) x.begin(), x.end()
#define discretize(x) sort(x.begin(), x.end()); x.erase(unique(x.begin(), x.end()), x.end());
#define FOR(i, x, n) for (ll i =x; i<=n; ++i) 
#define RFOR(i, x, n) for (ll i =x; i>=n; --i) 
using namespace std;
//using namespace __gnu_pbds;
//#define ordered_set tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>
//#define ordered_multiset tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update>
typedef long long ll;
typedef __int128 ull;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<ll, pi> pii;
typedef pair<pi, pi> piii;


ll arr[10005][105];
vector<ll> fenwick(1000005,0);

ll ps(ll i)
{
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
	while (i<1000005)
	{
		fenwick[i]+=v;
		i+=i&(-i);
	}
}

int main()
{
	ll n, m;
	input2(n, m);
	vector<ll> dis;
	for (ll i=0; i<n; ++i) for (ll j=0; j<m; ++j) {input(arr[i][j]); dis.pb(arr[i][j]);}
	discretize(dis);
	for (ll i=0; i<n; ++i) for (ll j=0; j<m; ++j) arr[i][j] = lb(all(dis), arr[i][j])-dis.begin() + 1;
	ll ans = 0;
	for (ll i=n-1; i>=0; --i)
	{
		sort(arr[i], arr[i]+m);
		for (ll j=0; j<m; ++j)  ans += ps(arr[i][j]);
		for (ll j=0; j<m; ++j) update(arr[i][j], 1);     
		//show(ans);
		ans += (n-i-1)*m*(m+1)/2;
	}
	print(ans, '\n');
	return 0;
}

