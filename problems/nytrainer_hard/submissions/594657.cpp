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

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int k, n;
	cin>>k>>n;
	vector<int> r(n+1), s(n+1), y(n+1);
	for (int i=1; i<=n; ++i)cin>>r[i];
	for (int i=1; i<=n; ++i)cin>>s[i];
	for (int i=1; i<=n; ++i)cin>>y[i];
	int low=-1, high=1000000001;
	while (low+1<high){
		int mid=(low+high)/2;
		bool can=0;
		vector<int> w(n+1, 0), c(n+1, 0), dp(k+1, -1000000001);
		dp[0]=0;
		for (int i=1; i<=n; ++i)if (r[i]>=mid)w[i]=max(0ll, s[i]-min(r[i]-mid, y[i])), c[i]=s[i]+min(r[i]-mid, y[i])-max(0ll, s[i]-min(r[i]-mid, y[i]));
		for (int i=1; i<=n; ++i)for (int j=k; j>=w[i]; --j)dp[j]=max(dp[j], dp[j-w[i]]+c[i]);
		for (int i=0; i<=k; ++i)can|=(k<=i+dp[i]);
		if (can)low=mid;
		else high=mid;
	}
	if (low==-1)cout<<"just cry lah!";
	else cout<<low;
}