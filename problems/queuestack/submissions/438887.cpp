#include <bits/stdc++.h>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/tree_policy.hpp>
//#include "bits_stdc++.h"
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
//#define ordered_multiset tree<int, null_type, less_equal<int>, srb_tree_tag, tree_order_statistics_node_update>
typedef long long ll;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<ll, pi> piii;
typedef pair<pi, pi> pii;
ll arr[500005];
priority_queue<ll, vector<ll>, greater<ll> > emp;
priority_queue<ll, vector<ll>, greater<ll> > pq[500005];
deque<ll> q;
ll unite(ll x, ll y) // small to large merging in O(nlogn)
{
	if (pq[x].size()<pq[y].size()) swap(x,y);
	while (pq[y].size())
	{
		pq[x].push(pq[y].top());
		pq[y].pop();
	}
	return x;
}

int main()
{
	ll t;
	input(t);
	while (t--)
	{
		ll n, ans = 0;
		input(n);
		q.clear();
		for (ll i=0; i<n; ++i) input(arr[i]);
		for (ll i=0; i<n; ++i) 
		{
			pq[i] = emp;
			pq[i].push(arr[i]);
			q.pb(i);
		}
		for (ll i=1; i<=n; ++i)
		{
			while (pq[q.front()].top()!=i)
			{
				assert(q.size()>1);
				ll now = q.front(); q.pop_front();
				q.front() = unite(q.front(), now);
			}
			ans += (pq[q.front()].size()-1)*2+1;
			pq[q.front()].pop(); // remove i
			q.pb(q.front());
			q.pop_front();
			
		}
		print(ans, '\n');
	}
	return 0;
}
