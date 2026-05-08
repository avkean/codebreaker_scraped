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
typedef pair<ll, ll> pi;
ll n, k;
ll inversioncount(string x)
{
	ll ans = 0;
	ll ps1[n];
	ps1[0] = 0;
	for (ll i=0; i<n; ++i) 
	{
		if (i!=0) ps1[i] = ps1[i-1];
		if (x[i]=='1') ps1[i]++;
		else ans+=ps1[i];
	}
	return ans;
}
int main()
{
	string x;
	cin >> n >> k;
	cin >> x;
	ll ans = LLONG_MAX;
	//show(ans);
	for (ll i=0; i<=k; ++i)
	{
		string copy = x;
		ll left = i;
		for (ll j=0; j<n; ++j)
		{
			if (left==0) break;
			if (copy[j]=='1')
			{
				copy[j]='0';
				left--;
			}
		}
		left = k-i;
		for (ll j=n-1; j>=0; --j)
		{
			if (left==0) break;
			if (copy[j]=='0')
			{
				copy[j]='1';
				left--;
			}
		}
		ans = min(ans, inversioncount(copy));
		//show(ans);

	}
	cout << ans << endl;
	return 0;
}