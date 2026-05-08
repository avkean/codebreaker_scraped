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

const int MOD = 1e9+7;

int expo(__int128 a, int b){
	__int128 result = 1;
	a%=MOD;
	while (b>0){
		if (b%2){
			result = (result*a)%MOD;
		}
		a = (a*a)%MOD;
		b/=2;
	}
	return result;
}

int32_t main(){
	int n, m, h, k, h1;
	cin>>n>>m>>h>>k, h1=expo(h+1, k);
	vector<int> dp(n+1, 1);
	for (int i=1; i<=k; ++i)dp[i]=(dp[i-1]*m)%MOD;
	dp[k+1]=(m*((dp[k]-h1+MOD)%MOD))%MOD;
	for (int i=k+2; i<=n; ++i)dp[i]=((m*dp[i-1])%MOD-((((m-h-1)*h1)%MOD)*dp[i-k-1])%MOD+MOD)%MOD;
	cout<<dp[n];
}
