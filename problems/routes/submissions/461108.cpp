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

// UFDS
vector<ll> link1, size1;
ll find(ll x) {return (link1[x]==x)?x:link1[x] = find(link1[x]);}
void unite(ll x, ll y)
{
	x= find(x), y = find(y);
	if (x==y) return;
	if (size1[x]<size1[y]) swap(x,y);
	link1[y] = x;
	size1[x]+=size1[y];
}
bool same(ll x, ll y) {return find(x)==find(y);}
int main()
{
	ll n, e, d, x, y;
	input3(n, e,d);
	link1.resize(2*n);
	size1.resize(2*n, 1);
	for (ll i=0; i<2*n; ++i) link1[i] = i;
	for (ll i=0; i<e; ++i)
	{
		input2(x, y);
		unite(x, y+n);
		unite(x+n, y);
	}
	while (d--)
	{
		input2(x, y);
		if (same(x, y) && same(x, y+n))
		{
			cout << "both" << endl;
		}
		else if (same(x,y))
		{
			cout << "even" << endl;
		}
		else if (same(x,y+n))
		{
			cout << "odd" << endl;
		}
		else
		{
			cout << "none" << endl;
		}
	}
	
	return 0;
}
