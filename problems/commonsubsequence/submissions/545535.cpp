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

const int MOD=1000000007;

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n, m;
	cin>>n>>m;
	vector<int> a(n+1), b(m+1);
	vector<vector<int> > dp(n+1, vector<int>(m+1, 0));
	for (int i=1; i<=n; ++i)cin>>a[i];
	for (int i=1; i<=m; ++i)cin>>b[i];
	for (int i=0; i<=n; ++i)dp[i][0]=1;
	for (int i=0; i<=m; ++i)dp[0][i]=1;
	for (int i=1; i<=n; ++i)for (int j=1; j<=m; ++j)dp[i][j]=(dp[i-1][j]+dp[i][j-1]-(a[i]!=b[j]?dp[i-1][j-1]:0)+MOD)%MOD;
	cout<<dp[n][m];
}

