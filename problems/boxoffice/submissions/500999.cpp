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


int main()
{
	ll n, a, b, c;
	input4(n, a, b, c);
	vector<pi> op(n), op2(n);
	vector<ll> ans(n);
	for (ll i=0; i<n; ++i) {input2(op[i].f, op[i].s); op2[i] = mp(op[i].f, i);}
	sort(all(op2));
	op2.pb(mp(LLONG_MAX, 0));
	ll last[3] = {-1, -1, -1};
	priority_queue<pi, vector<pi> , greater<pi> > pq1;
	queue<pi> q2;
	priority_queue<pi> pq3;
	for (ll i=0; i<=n; ++i)
	{
		//show(i);
		ll t= op2[i].f, h = op[op2[i].s].s;
		//show2(t, h);
		while (last[0] <= t && pq1.size())
		{
			pi now = pq1.top();
			//show(now.s);
			pq1.pop();
			last[0] = max(last[0], op[now.s].f);
			last[0]+=a;
			ans[now.s] = last[0];
		}
		while (last[1] <= t && q2.size())
		{
			pi now = q2.front();
			//show(now.s);
			q2.pop();
			last[1] = max(last[1], op[now.s].f);
			last[1]  += b;
			ans[now.s] = last[1];
		}
		while (last[2] <= t && pq3.size())
		{
			pi now = pq3.top();
			//show(now.s);
			pq3.pop();
			last[2] = max(last[2], op[now.s].f);
			last[2]+=c;
			ans[now.s] = last[2];
		}
		//show3(last[0], last[1], last[2]);
		ll size1 = pq1.size() + (last[0] > t);
		ll size2 = q2.size() + (last[1] > t);
		ll size3 = pq3.size() + (last[2] > t);
		ll minsize = min(size1, min(size2, size3));
		//show3(size1, size2, size3);
		//show(minsize);
		if (minsize==size1) pq1.push(mp(h, op2[i].s));
		else if (minsize==size2) q2.push(mp(h, op2[i].s));
		else pq3.push(mp(h, op2[i].s));
	}
	for (ll i=0; i<n; ++i) print(ans[i], '\n');
	return 0;
}
