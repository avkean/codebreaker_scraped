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
	int n, k;
	cin>>n>>k;
	vector<pair<char, pii> > vect(n+1);
	vector<vector<int> > dp(n+1, vector<int>(2*k+1, LLONG_MIN/2));
	for (int i=1; i<=n; ++i)cin>>vect[i].fi>>vect[i].se.fi>>vect[i].se.se;
	dp[0][k]=0;
	for (int i=1; i<=n; ++i){
		for (int j=0; j<=2*k; ++j)dp[i][j]=dp[i-1][j];
		if (vect[i].fi=='+'){for (int j=-k; j<=k; ++j)if (-k<=j+vect[i].se.fi&&j+vect[i].se.fi<=k)dp[i][j+k+vect[i].se.fi]=max(dp[i][j+k+vect[i].se.fi], dp[i-1][j+k]+vect[i].se.se);}
		else if (vect[i].fi=='-'){for (int j=-k; j<=k; ++j)if (-k<=j-vect[i].se.fi&&j-vect[i].se.fi<=k)dp[i][j+k-vect[i].se.fi]=max(dp[i][j+k-vect[i].se.fi], dp[i-1][j+k]+vect[i].se.se);}
		else if (!vect[i].se.fi){for (int j=-k; j<=k; ++j)dp[i][k]=max(dp[i][k], dp[i-1][j+k]+vect[i].se.se);}
		else for (int j=-k; j<=k; ++j)if (!(j%vect[i].se.fi))dp[i][j+k]=max(dp[i][j+k], dp[i-1][(j/vect[i].se.fi)+k]+vect[i].se.se);
	}
	cout<<*max_element(dp[n].begin(), dp[n].end());
}

