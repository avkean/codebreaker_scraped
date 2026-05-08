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
ll t, n, x, y;
string s;
ll ans[200005], sum[200005], bf[200005], ps= 0, pairs[200005];
priority_queue<ll, vector<ll>, greater<ll> > pq;
vector<ll> change;


void solve()
{
	while (pq.size()) pq.pop();
	input(n);
	change.assign(2*n,-1);
	for (ll i=0; i<2*n; ++i) ans[i]= 0, sum[i]= 0;
	cin >> s;
	for (ll i=0; i<n; ++i)
	{
		input2(x,y);
		x--; y--;
		pairs[i] = x;
		if (s[x]==s[y])
		{
			if (s[x]=='(') ans[x] = 1, sum[x]+=1;
			else ans[y] = 1, sum[y]-=1;
		}
		else
		{
			if (s[x]==')') ans[x] = 1, sum[x]-=1;
			else ans[y] = 1, sum[y]-=1;
			change[x] = y;
			bf[y] = x;
		}
	}
	ps=  0;
	for (ll i=0; i<2*n; ++i)
	{
		ps += sum[i];
		if (change[i]!=-1)pq.push(change[i]);
		while (ps < 0)
		{
			if (pq.empty()) {print(-1LL, '\n'); return;}
			ll now = pq.top();
			pq.pop();
			ps++;
			if (now <= i) ps++;
			else sum[now]++;
			swap(ans[now], ans[bf[now]]);
			
		}
	}
	while (ps<0)
	{
		if (pq.empty())  {print(-1LL, '\n'); return;}
		ll now = pq.top();
		pq.pop();
		swap(ans[now], ans[bf[now]]);
		ps+=2;
	}
	if (ps > 0) {print(-1LL, '\n'); return;}
	for (ll i=0; i<n; ++i) printf("%lld ", 1-ans[pairs[i]]);
	printf("\n");
	
	
}
int main()
{
	input(t);
	while (t--)  solve();
	return 0;
}