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

int n, k, l, vect[3005];

pii check(int pen){
	pair<long long,int> dp[n+1];
	dp[0]={0,0};
	for(int i=1; i<=n; i++){
		dp[i]=dp[i-1];
		long long cur=0;
		for(int j=i; j>=max(1ll,i-l+1); j--){
			cur+=vect[j];
			dp[i]=max(dp[i],make_pair(dp[j-1].first+cur-pen,dp[j-1].second-1));
		}
	}
	return dp[n];
}

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int temp=0;
	cin>>n>>k>>l;
	for (int i=1; i<=n; ++i)cin>>vect[i], temp+=max(0ll, vect[i]);
	int low=-1, high=300000001;
	while (low+1<high){
		int mid=(low+high)/2;
		if (-check(mid).se<=k)high=mid;
		else low=mid;
	}
	pii res=check(high);
	cout<<res.fi-res.se*high;
}
