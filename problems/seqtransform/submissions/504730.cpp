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
typedef pair<pi, ll> pii;
typedef pair<pi, pi> piii;


ll const INF = 1e13;
ll n, x, y;
string s;
ll w[400005];
vector<ll> layer[400005];

void solve01()
{
	priority_queue<ll> pq;
	ll sum = 0, ans = 0;
	for (ll i=1; i<=n; ++i)
	{
		for (ll u: layer[i]) pq.push(u), sum += u;
		sum -= pq.top();
		pq.pop();
		ans += sum;
	}
	print(ans, '\n');
}

void solve11()
{
	multiset<ll> ss;
	ll sum = 0, ans = 0;
	for (ll i=1; i<=n; ++i)
	{
		for (ll u: layer[i]) ss.insert(u), sum += u;
		auto left = *prev(ss.end());
		ss.erase(prev(ss.end()));
		if (ss.size()) ans += ll(ss.size()-1)* (*ss.begin()) + sum;
		sum -= left;
	}
	print(ans, '\n');
}

void solve10()
{
	ll ans = 0;
	vector<ll> ps(n+1), minn(n+1, INF), maxx(n+1, -INF);
	ps[0] = 0;
	for (ll i=1; i<=n; ++i) ps[i] = ps[i-1] + ll(layer[i].size()) - 1;
	ll l = 1;
	while (l <=n && ps[l] == 0) l++;
	if (l > n) print(0LL, '\n');
	ll r = l;
	while (r <=n && ps[r] == 1) r++;
	for (ll i=l; i<=n; ++i) 
	{
		if (i!=r) minn[i] = minn[i-1], maxx[i] = maxx[i-1];
		for (ll u: layer[i]) minn[i] = min(minn[i], u), maxx[i] = max(maxx[i], u), ans += u;
	}
	ll ans1 = ans - max(minn[r-1], maxx[n-1]), ans2 = ans -max( maxx[r-1], maxx[n-1]);
	for (ll i=r; i<n; ++i)  ans1 += (ps[i]-1)*min(minn[r-1], minn[i]), ans2 += (ps[i]-1)*min(maxx[r-1], minn[i]);
	print(min(ans1, ans2), '\n');
}

int main()
{
	input3(n, x, y);
	if (x==0 && y==0) {print(0LL, '\n'); exit(0);} // case 1
	cin >> s;
	for (ll i=0; i<n; ++i) input(w[i]);
	ll ps = 0, cnt =0;
	for (ll i=0; i<n*2; ++i)
	{

		if (s[i]=='(') {ps++, layer[ps].pb(w[cnt++]);}
		else {ps--;}
	}
	if (x==0 && y==1) solve01(); // case 2
	else if (x==1 && y==1) solve11(); // case 3
	else solve10(); // gay case
	return 0;
}
