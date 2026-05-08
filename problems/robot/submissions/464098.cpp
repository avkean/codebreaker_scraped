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
#define all(x) x.begin(), x.end()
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
typedef pair<pi, pi> pii;

ll arr[200005], leftt[200005], rightt[200005];
vector<pi> vect;
ll ansl[200005], ansr[200005];
int main()
{
	ll n;
	input(n);
	for (ll i=0; i<n; ++i) {input(arr[i]); vect.pb(mp(arr[i], i));}
	deque<ll> dqf, dqb;
	for (ll i=0; i<n; ++i) 
	{
		while (dqf.size() && arr[dqf.back()] <= arr[i]) dqf.pop_back();
		if (dqf.size()) leftt[i] = dqf.back();
		else leftt[i] = -1;
		dqf.pb(i);
	}
	for (ll i=n-1; i>=0; --i) 
	{
		while (dqb.size() && arr[dqb.back()] <= arr[i]) dqb.pop_back();
		if (dqb.size()) rightt[i] = dqb.back();
		else rightt[i] = -1;
		dqb.pb(i);
	}
	sort(vect.begin(), vect.end(), greater<pi>());
	for (ll i=0; i<n; ++i)
	{
		ll now = vect[i].s;
		if (rightt[now]==-1) ansr[now] = n-now;
		else ansr[now] = ansl[rightt[now]] + rightt[now] - now;
		if (leftt[now]==-1) ansl[now] = now + 1;
		else ansl[now] = ansr[leftt[now]] +  now - leftt[now];
	}
	for (ll i=0; i<n; ++i) print(ansr[i], ' ');
	
	return 0;
}