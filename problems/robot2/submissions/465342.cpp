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
typedef __int128  sll;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<ll, pi> pii;
typedef pair<pi, pi> piii;
ll n, x, y;
pi sum;
string s;
vector<pi> converted;

pi operator &(pi& a, pi & b)
{
	return mp(a.f + b.f, a.s + b.s);
}
pi operator |(pi& a, pi& b)
{
	return mp(a.f - b.f, a.s - b.s);
}
bool check(ll counter)
{
	ll ind = -1;
	pi newsum = sum;
	for (ll i=0; i<=n-counter; ++i)
	{
		//show(1);
		if (i) {newsum = newsum&converted[i-1];}
		//show(2);
		while (ind+1<n && ind-i+1<counter)
		{
			ind++;
			//show(ind);
			newsum = newsum|converted[ind];
		}
		//show(2);
		ll dif = abs(newsum.f - x) + abs(newsum.s - y);
		if (counter>=dif and (counter-dif)%2==0) return true;
	}
	return false;

}
int main()
{
	input(n);
	cin >> s;
	sum = mp(0, 0);
	input2(x,y);
	converted.resize(n);
	if (n%2 != (abs(x)+abs(y))%2 || n < abs(x)+abs(y)) {print(-1LL, '\n'); exit(0);}
	for (ll i=0; i<n; ++i) 
	{
		if (s[i]=='U') converted[i] = mp(0, 1);
		else if (s[i]=='D')  converted[i] = mp(0, -1);
		else if (s[i]=='L')  converted[i] = mp(-1, 0);
		else converted[i] = mp(1, 0);
		sum = sum&converted[i];
	}
	//show2(sum.f, sum.s);
	if (sum.f==x and sum.s==y) {print(0LL, '\n'); exit(0);}
	ll lo = 1, hi = n;
	while (lo!=hi)
	{
		ll mid = (lo+hi)/2;
		if (check(mid)) hi = mid;
		else lo = mid+1;
	}
	print(lo, '\n');
	return 0;
}

