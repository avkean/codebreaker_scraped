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


int main()
{
	ll n, ans = 0;
	input(n);
	vector<pi> nigga(n);
	multiset<ll> ms;
	for (ll i=0; i<n; ++i) {input2(nigga[i].s, nigga[i].f); nigga[i].f*=-1;}
	sort(nigga.begin(),  nigga.end());
	for (ll i=0; i<n; ++i)
	{
		swap(nigga[i].f, nigga[i].s);
		if (ms.size() && ms.lb(nigga[i].f+nigga[i].s)!=ms.begin())
		{
			ms.erase((--ms.lb(nigga[i].f+nigga[i].s)));
			ans++;
		}
		ms.insert(nigga[i].f);
	}
	print(ans, '\n');
			
	return 0;
}
