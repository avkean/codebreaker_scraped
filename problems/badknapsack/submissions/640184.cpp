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
	int n, k;
	cin>>n>>k;
	vector<int> vect(n+1), psum(n+1, 0), dp(k+1, 0);
	for (int i=1; i<=n; ++i)cin>>vect[i];
	sort(vect.begin()+1, vect.end());
	for (int i=1; i<=n; ++i)psum[i]=psum[i-1]+vect[i];
	dp[0]=1;
	int ans=psum[n];
	for (int i=n; i>=1; --i){
		for (int j=k; j>=vect[i]; --j)dp[j]|=dp[j-vect[i]];
		for (int j=max(k-vect[i]+1, psum[i-1]); j<=k; ++j)if (dp[j-psum[i-1]])ans=min(ans, j);
	}
	cout<<ans;
}