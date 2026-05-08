#include <bits/stdc++.h>
//#include "bits_stdc++.h"
#define f first
#define s second
#define mp make_pair
#define pb push_back
#define lb lower_bound
#define ub upper_bound
#define show(x) cerr << #x << " is " << x << endl;
#define show2(x,y) cerr << #x << " is " << x << " " << #y << " is " << y << endl;
#define show3(x,y,z) cerr << #x << " is " << x << " " << #y << " is " << y << " " << #z << " is " << z << endl;
using namespace std;
typedef long long ll;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<ll, pi> pii;

int main()
{
	ll n;
	ll ans = -LLONG_MAX;
	ll cur = 0;
	ll mink = LLONG_MAX;
	cin >> n;
	ll a[n], k[n];
	for (ll i=0; i<n; ++i)  cin >> a[i];
	for (ll i=0; i<n; ++i)  cin >> k[i];
	for (ll i=0; i<n; ++i)
	{
		if (i!=0) cur-=mink;
		mink = min(mink, k[n-i-1]);
		ans = max(ans, cur+ a[n-i-1]);
	}
	cout << ans << endl;
	
	return 0;
}
