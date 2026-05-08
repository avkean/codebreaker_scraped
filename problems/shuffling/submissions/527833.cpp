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
#include <random>
#include <fstream>
using namespace std;

#define int long long
#define pii pair<int, int>
#define mp make_pair
#define pb push_back
#define fi first
#define se second

const int MOD = 1e9+7;

int32_t main(){
	int n, m, a, b;
	string s;
	cin>>n>>m>>s;
	vector<int> r(n+1), psum(n+1, 0);
	vector<vector<int> > dp(n+1, vector<int>(n+1, 0));
	for (int i=1; i<=n; ++i)r[i]=i;
	while (m--)cin>>a>>b, r[a]<b&&(r[a]=b);
	for (int i=1; i<=n; ++i)psum[i]=s[i-1]-'0'+psum[i-1], r[i]<r[i-1]&&(r[i]=r[i-1]);
	dp[0][0]=1;
	for (int i=1; i<=n; ++i)for (int j=max(0ll, psum[r[i]]-r[i]+i); j<=min(i, psum[r[i]]); ++j)dp[i][j]=(dp[i-1][j]+(j?dp[i-1][j-1]:0))%MOD;
	cout<<dp[n][psum[n]];
}
