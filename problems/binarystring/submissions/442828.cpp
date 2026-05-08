#include <bits/stdc++.h>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/tree_policy.hpp>
//#include "bits_stdc++.h"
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
typedef pair<pi, ll> pii;

int main()
{
	string s;
	ll n, m;
	input2(n, m);
	cin >> s;
	vector<pi> cc;
	for (ll i=1; i<n-1; ++i)
	{
		if (s[i]!='?') continue;
		if (cc.empty() || cc.back().s!=i-1) cc.pb(mp(i, i));
		else cc.back().s = i;
	}
	vector<string> answer;
	for (ll i=0; i<2; ++i)
	{
		for (ll j=0; j<2; ++j)
		{
			// Rule out invalid cases
			// IDEA: same -> even m
			// different -> odd m
			if (s[0]!='?' && s[0]-'0'!=i) continue;
			if (s[n-1]!='?' && s[n-1]-'0'!=j) continue;
			if ((i==j && m%2) || (i!=j && m%2==0)) continue;
			// process
			ll counter = 0;
			string news = s;
			news[0] = ('0'+i), news[n-1] = ('0'+j);
			for (ll i=1; i<n-1; ++i) if (news[i]=='?') news[i] = '0';
			for (ll i=0; i<n-1; ++i) if (news[i]!=news[i+1]) counter++;
			// Only cases where counter > m is where a group of '?' is sanwiched by 1...1
			if (counter>m)
			{
				for (ll k=cc.size()-1; k>=0 && counter>m; --k)
				{
					ll l = cc[k].f, r = cc[k].s;
					//show2(l, r);
					if (news[l-1]!='1' || (news[r+1]!='1')) continue;
					for (ll x=l; x<=r; ++x) news[x] = '1';
					counter-=2;
				}
			}
			// A ususal process of zigzag between '0' and '1' starting from back
			// Assume '?' is filled with 0
			// If ending is at 1, skip the last one -> .s-1, else .s
			// If start is at 1, skip the first one ->.f+1, else .f
			// This unneccessily cost more lexographically and useless
			else if (counter<m)
			{
				for (ll k=cc.size()-1; k>=0 && counter<m; --k)
				{
					ll l = cc[k].f, r = cc[k].s;
					//show2(l, r);
					ll start, end;
					if (news[l-1]=='1') start = l+1;
					else start = l;
					if (news[r+1]=='1') end = r-1;
					else end = r;
					for (ll x=end; x>=start && counter<m; x-=2)
					{
						news[x]='1';
						counter+=2;
					}
				}
			}
			if (counter==m) answer.pb(news);
		}
	}
	if (answer.empty()) {print(-1LL, '\n');}
	else {cout << *min_element(answer.begin(), answer.end()) << endl;}
	return 0;
}
