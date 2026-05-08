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
#define pii pair<int, int>
#define mp make_pair
#define pb push_back
#define fi first
#define se second

int n, k, l, vect[3005], psum[3005];

pii check(int pen){
	vector<pii>dp(n+1, mp(LLONG_MIN/2, LLONG_MIN/2));
	dp[0]=mp(0, 0);
	deque<int> deq(1, 0);
	for (int i=1; i<=n; ++i){
		if (deq[0]<i-l)deq.pop_front();
		dp[i]=max(dp[i-1], mp(dp[deq[0]].fi+psum[i]-psum[deq[0]]-pen, dp[deq[0]].se-1));
		while (deq.size()&&mp(dp[deq.back()].fi-psum[deq.back()], dp[deq.back()].se)<mp(dp[i].fi-psum[i], dp[i].se))deq.pop_back();
		deq.pb(i);
	}
	return dp[n];
}

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>n>>k>>l;
	for (int i=1; i<=n; ++i)cin>>vect[i], psum[i]=psum[i-1]+vect[i];
	int low=-1, high=300000001;
	while (low+1<high){
		int mid=(low+high)/2;
		if (-check(mid).se<=k)high=mid;
		else low=mid;
	}
	pii res=check(high);
	cout<<res.fi-res.se*high;
}