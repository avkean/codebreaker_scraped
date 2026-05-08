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
using namespace std;
 
#define int long long
#define pb push_back
#define mp make_pair
#define pii pair<int, int>
#define fi first
#define se second

int32_t main(){
	int n;
	cin>>n;
	vector<int> vect(n+1);
	vector<pii> dp(n+1, mp(0, 0));
	for (int i=1; i<=n; ++i)cin>>vect[i];
	for (int i=1; i<=n; ++i)for (int j=i-1, t=vect[i]; j>=0; t+=vect[j], --j)if (t>=dp[j].se){dp[i]=mp(dp[j].fi+1, t);break;}
	cout<<dp[n].fi;
}
