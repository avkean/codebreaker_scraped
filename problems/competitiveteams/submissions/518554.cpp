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
typedef unsigned long long ull;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<ll, pi> pii;
typedef pair<pi, pi> piii;

// Sqrt root decomp of value -> there can be at most sqrt(n) distinct size = bruteforce

ll par[100005], siz[100005];
ll find(ll x){return ((par[x]==x)?x:par[x] = find(par[x]));}
void unite(ll x, ll y){ if ((x=find(x)) != (y=find(y))) {par[y] = x; siz[x] += siz[y];}}

int main()
{
	ll n,q, x, y, c, t;
	map<ll, ll> ss;
	input2(n,q);
	for (ll i=1; i<=n; ++i) {par[i] = i; siz[i] = 1;}
	ss[1] = n;
	while (q--)
	{
		input(t);
		if (t==1)
		{
			input2(x, y);
			x = find(x), y= find(y);
			if (x==y) continue;
			if (--ss[siz[x]] == 0) ss.erase(siz[x]);
			if (--ss[siz[y]] == 0) ss.erase(siz[y]);
			unite(x, y);
			ss[siz[find(x)]]++;
		}
		else
		{
			input(c);
			auto slide = ss.begin();
			ll counter = 0,ans = 0;
			for (auto it = ss.begin(); it!=ss.end(); ++it)
			{
				while (slide!=it && slide->f + c <= it->f) {counter += slide->s; ++slide;}
				ans += counter* it->s;
				if (c==0) ans += it->s*(it-> s-1)/2;
				//show2(counter, it-> s);

			}
			print(ans, '\n');
		}
	}
	return 0;
}
