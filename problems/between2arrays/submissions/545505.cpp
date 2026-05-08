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

const int MOD = 998244353;

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n, ans=0;
	cin>>n;
	vector<int> a(n+1), b(n+1);
	vector<vector<int> > dp(n+1, vector<int>(3005, 0));
	for (int i=1; i<=n; ++i)cin>>a[i];
	for (int i=1; i<=n; ++i)cin>>b[i];
	dp[0][0]=1;
	for (int i=1; i<=n; ++i){
		for (int j=0, sum=0; j<=3000; ++j){
			sum+=dp[i-1][j];
			if (a[i]<=j&&j<=b[i])dp[i][j]=(dp[i][j]+sum)%MOD;
		}
	}
	for (int i=0; i<=3000; ++i)ans=(ans+dp[n][i])%MOD;
	cout<<ans;
}

