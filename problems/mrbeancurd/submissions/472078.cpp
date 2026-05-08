#include <cstdio>
#include <stdio.h>
#include <stdbool.h>
#include <iostream>
#include <map>
#include <vector>
#include <climits>
#include <stack>
#include <string>
#include <queue>
#include <algorithm>
#include <set>
#include <unordered_set>
#include <unordered_map>
#include <cmath>
#include <cctype>
#include <bitset>
#include <iomanip>
#include <cstring>
#include <numeric>
#include <cassert>
using namespace std;
 
#define int long long
#define pb push_back
#define mp make_pair
#define pii pair<int, int>
#define fi first
#define se second

int32_t main(){
	int n, k, mx=0;
	cin>>n>>k;
	vector<pii> vect(k), dp(n+1, mp(LLONG_MAX/2, LLONG_MAX/2));
	for (int i=0; i<k; ++i)cin>>vect[i].se>>vect[i].fi, mx=max(mx, vect[i].se);
	if (!mx){
		cout<<"Mr Beancurd is doomed!!!";
		return 0;
	}
	dp[0]=mp(0, 0);
	for (int i=1; i<=n; ++i)for (auto c:vect){
		dp[i]=min(dp[i], mp(c.fi+dp[max(0ll, i-c.se)].fi, 1+dp[max(0ll, i-c.se)].se));
	}
	cout<<dp[n].fi<<" "<<dp[n].se;
}
