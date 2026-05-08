#include <bits/stdc++.h>
//#include "bits_stdc++.h"
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#define endl '\n'
#define f first
#define s second
#define pb push_back
#define mp make_pair
#define lb lower_bound
#define ub upper_bound
#define input(x) scanf("%d", &x);
#define input2(x, y) scanf("%lld%lld", &x, &y);
#define input3(x, y, z) scanf("%lld%lld%lld", &x, &y, &z);
#define input4(x, y, z, a) scanf("%lld%lld%lld%lld", &x, &y, &z, &a);
#define print(x, y) printf("%d%c", x, y);
#define show(x) cerr << #x << " is " << x << endl;
#define show2(x,y) cerr << #x << " is " << x << " " << #y << " is " << y << endl;
#define show3(x,y,z) cerr << #x << " is " << x << " " << #y << " is " << y << " " << #z << " is " << z << endl;
#define all(x) x.begin(), x.end()
#define discretize(x) sort(x.begin(), x.end()); x.erase(unique(x.begin(), x.end()), x.end());
#define FOR(i, x, n) for (ll i =x; i<=n; ++i) 
#define RFOR(i, x, n) for (ll i =x; i>=n; --i) 
using namespace std;
using namespace __gnu_pbds;
//#define ordered_set tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>
#define ordered_multiset tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update>
typedef int ll;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<ll, pi> pii;
typedef pair<pi, pi> piii;

vector<ll> stk[2000005];
ll ptr[2000005], par[2000005], loc[2000005], siz[2000005];
ll find(ll x) {return (par[x]==x?x:par[x] = find(par[x]));}
void unite(ll x, ll y) {if ((x=find(x))!=(y=find(y))) {if (siz[x]>siz[y]) swap(x,y); siz[y] += siz[x]; par[x] = y; }}


int main() {
	ll n, ans = 0;
	input(n);
	stk[1].resize(n+1);
	for (ll i=0; i<=n; ++i) {ptr[i] = 0, par[i] = i; loc[i] = 1; siz[i] = 1;}
	for (ll i=0; i<n; ++i) {input(stk[1][i]) stk[1][i]--;}
	for (ll i=n-1; i>=0; --i)
	{
		ll no = loc[find(i)];
		ans = max(ans, no);
		while (find(i)!= find(stk[no][ptr[no]]))
		{
			unite(stk[no][ptr[no]], i);
			ptr[no]++;
		}
		ptr[no]++;
		loc[find(i)]++;
		stk[loc[find(i)]].pb(find(i));

	}
	print(ans, '\n');
}
