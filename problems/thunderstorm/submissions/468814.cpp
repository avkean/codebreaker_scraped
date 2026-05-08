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
typedef pair<ll, pi> pii;
typedef pair<pi, pi> piii;

ll n, q, now = 1, l, r, tem;
vector<ll> fenwick(1000005,0);

ll ps(ll i)
{
	ll sum=0;
	while (i>0)
	{
		sum = (sum + fenwick[i] + 2)%2;
		i-=i&(-i);
	}
	return sum;
}
void update(ll i, ll v)
{
	while (i<n+5)
	{
		fenwick[i] = (fenwick[i] + v + 2)%2;
		i+=i&(-i);
	}
}

void rangeupdate(ll l, ll r, ll v)
{
	update(l,v);
	update(r+1,v);
}

ll move(ll ind)
{
	while (ind+1<=n && (ps(ind)%2!=1 || ps(ind+1)%2!=0)) ind++;
	return ind;
	
}
int main()
{
	input2(n, q);
	for (ll i=1; i<=n; ++i) {input(tem); rangeupdate(i, i, tem);}
	print(now = move(now), '\n');
	while (q--)
	{
		input2(l ,r);
		rangeupdate(l, r, 1);
		print(now = move(now), '\n')
	}
	
	
	return 0;
}

