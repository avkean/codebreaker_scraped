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
	int n, ans=1;
	cin>>n;
	vector<int> vect(n);
	vector<vector<int> > div(400005);
	vector<bool> dp(400005, 0);
	for (int i=0; i<n; ++i)cin>>vect[i];
	sort(vect.begin(), vect.end());
	dp[1]=1;
	for (int i=1; i<400005; ++i)for (int j=i; j<400005; j+=i)div[j].pb(i);
	for (int i=vect[0]; i<400005; ++i){
		int c=*(upper_bound(vect.begin(), vect.end(), i)-1);
		for (auto a:div[i])if (dp[a]&&i-a<c)dp[i]=1;
		if (dp[i])ans=i;
	}
	cout<<ans;
}

