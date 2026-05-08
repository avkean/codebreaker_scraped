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
mt19937_64 rnd(chrono::steady_clock::now().time_since_epoch().count());
//using namespace __gnu_pbds;
//#define ordered_set tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>
//#define ordered_multiset tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update>
typedef long long ll;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<ll, pi> pii;
typedef pair<pi, pi> piii;


ll solve()
{
	ll n, m;
	cin >> n >> m;
	vector<pair<ll, char> > v1(m);
	vector<pair<vector<ll>, vector<ll> > > v2;
	for (ll i=0; i<m; ++i) {cin >> v1[i].s >> v1[i].f;}
	sort(all(v1));
	for (ll i=0; i<m; ++i)
	{
		if (i==0 || (v1[i].s=='R' && v1[i-1].s == 'L')) v2.pb(pair<vector<ll>, vector<ll> > ());
		if (v1[i].s == 'R') v2.back().f.pb(v1[i].f);
		else v2.back().s.pb(v1[i].f);
	}
	ll k = v2.size();
	ll ans = 0;
	for (ll i=0; i<k; ++i)
	{
		//show(i);
		vector<ll> le =  v2[i].f, ri = v2[i].s;
		ll sum1 = accumulate(all(le), 0LL), sum2 = accumulate(all(ri), 0LL);
		if (i==0 && le.size()==0) 
		{
			ans += sum2 - (ri.size() * (ri.size() + 1)/2);
		}
		else if (i== k-1 && ri.size() == 0) 
		{
			ans += n * (n + 1)/2 - (n-le.size()) * (n-le.size() + 1)/2 - sum1;
		}
		else
		{
			ans += le.back() * (le.back() + 1)/2 - (le.back() - le.size()) * (le.back() - le.size() + 1)/2 - sum1; // for le
			ans += sum2 - ((ri[0] + ri.size()-1) * (ri[0] + ri.size())/2 - (ri[0]-1) * (ri[0])/2); // for ri
			ans += (ri[0] - le.back() - 1) * max(ll(le.size()), ll(ri.size())); // fill in middle gap
		}
	}
	//show(ans);
	return ans;
	
}

int main()
{
	ll tc;
	cin >> tc;
	ll ans = 0;
	for (ll i=0; i<tc; ++i) ans += solve();
	cout << ans << endl;
	return 0;
}


