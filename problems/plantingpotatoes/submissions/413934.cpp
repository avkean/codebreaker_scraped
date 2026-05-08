#include <bits/stdc++.h>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/tree_policy.hpp>
//#include "bits_stdc++.h"
#include <stdio.h>
#include <algorithm>
#include <memory.h>
#define f first
#define s second
#define pb push_back
#define mp make_pair
#define lb lower_bound
#define ub upper_bound
#define input(x) scanf("%lld", &x);
#define print(x, y) printf("%lld%c", x, y);
#define show(x) cerr << #x << " is " << x << endl;
#define show2(x,y) cerr << #x << " is " << x << " " << #y << " is " << y << endl;
#define show3(x,y,z) cerr << #x << " is " << x << " " << #y << " is " << y << " " << #z << " is " << z << endl;
#define discretize(x) sort(x.begin(), x.end()); x.erase(unique(x.begin(), x.end()), x.end());
using namespace std;
//using namespace __gnu_pbds;
#define ordered_set tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>
#define ordered_multiset tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update>
typedef long long ll;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<ll, pi> pii;


int main()
{
	ll n, m, k, ans = 0;
	string farm;
	input(n); input(m); input(k);
	cin >> farm;
	vector<ll> ps(n, 0);
	for (ll i=0; i<n; ++i)
	{
		if (farm[i]=='x') ps[i]++;
		if (i) ps[i]+=ps[i-1];
	}
	for (ll i=0; i<n; ++i)
	{
		ll lo = 0, hi = n*m-1;
		while (lo!=hi)
		{
			ll mid = (lo+hi+1)/2;
			ll counter = 0;
			if (mid/n==0)
			{
				counter += ps[mid];
				if (i) counter-=ps[i-1];
			}
			else
			{
				counter+= (mid/n)*ps[n-1];
				if (i) counter-=ps[i-1];
				counter+=ps[mid%n];
			}
			if (counter<=k) lo = mid;
			else hi = mid-1;
		}
		ans = max(ans, lo-i+1);
	}
	print(ans, '\n');
	
	return 0;
}