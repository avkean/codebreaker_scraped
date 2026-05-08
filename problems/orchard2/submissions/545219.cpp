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

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n, m, t;
	cin>>n>>m>>t;
	vector<vector<int> > val(n, vector<int>(m+1)), cost(n, vector<int>(m+1)), dp(m+1, vector<int>(t+1, 0));
	for (int i=n-1; i>=0; --i)for (int j=1; j<=m; ++j)cin>>val[i][j];
	for (int i=n-1; i>=0; --i)for (int j=1; j<=m; ++j)cin>>cost[i][j];
	for (int i=1; i<=m; ++i)for (int j=0, sum=0, time=0; j<n; ++j){
		sum+=val[j][i];
		time+=cost[j][i];
		for (int l=0; l<=t; ++l)dp[i][l]=max(dp[i][l], dp[i-1][l]);
		for (int l=t; l>=time; --l)dp[i][l]=max(dp[i][l], dp[i-1][l-time]+sum);
		
	}
	cout<<dp[m][t];
}

