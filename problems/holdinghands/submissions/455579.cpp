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

int main()
{
	ll n, ans = LLONG_MIN;
	input(n);
	bool c[n];
	ll d[n];
	vector<ll> zero, one;
	for (ll i=0; i<n; ++i) cin >> c[i];
	for (ll i=0; i<n; ++i) cin >> d[i];
	for (ll i=0; i<n; ++i)
	{
		if (c[i]) one.pb(d[i]);
		else zero.pb(d[i]);
	}
	sort(all(one), greater<ll>());
	sort(all(zero), greater<ll>());
	vector<ll> pszero(zero.size(), 0), psone(one.size(), 0);
	pszero[0] = zero[0]; psone[0] = one[0];
	for (ll i=1; i<zero.size(); ++i) pszero[i]  = pszero[i-1] + zero[i];
	for (ll i=1; i<one.size(); ++i) psone[i]  = psone[i-1] + one[i];
	for (ll i=0; i<one.size(); ++i) // iterate for all no. of 1 connected directly to root
	{
		ll longone = one.size() - i; // imply that these join into main chain -> >=1
		//if (zero.size() - longone<0) continue;
		// edges case: longone < 2 -> no such zero/one exist in main  chain
		ll now;
		if (c[0])
		{
			ll zeroleaf = zero.size()- longone + 1;
			// choose the maximum (longone-2) to be at the top
			now= (((longone-2<0)?0: psone[longone-2]) + ((longone-2<0)?0:pszero[longone-2])) * (zeroleaf - 1) 
			- (psone.back() -((longone-2<0)?0:psone[longone-2])) 
			- (longone-2<0?zero.back():(zero[longone-2]))*i;
			if (longone-2>=0) //  try choose minimum (last one) instead
			{
				now += max(0LL, (zero.back() -zero[longone-2]) * (zeroleaf - 1) - (zero.back() - zero[longone-2])*i);
			}
		}
		else
		{
			// 0 before negate 1 above (by factoring out its weight and add to ans later)
			// then, only need to consider zeroleaf -1 which not paired up with one above
			// each got sum of all 0, 1 above it
			// oneleaf also minus off some
			ll zeroleaf = zero.size() - longone; // zero which is leaf of main chain
			now = (psone[longone-1] + ((longone-2<0)?0:pszero[longone-2])) * (zeroleaf - 1) 
			- (psone.back() - psone[longone-1]);
		}
		ans = max(ans, now);
		
	}
	ans += pszero.back();
	print(ans, '\n');
	return 0;
}
