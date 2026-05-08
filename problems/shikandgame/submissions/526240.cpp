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
	int n, e, t;
	cin>>n>>e>>t;
	vector<int> dp(n+1, 0), vect(n+1, 0);
	deque<int> deq(1, 0);
	for (int i=1; i<=n; ++i)cin>>vect[i];
	for (int i=1, mn=LLONG_MAX/2; i<=n; ++i){
		while (deq.size()&&2*vect[i]-2*vect[deq[0]+1]>t)mn=min(mn, dp[deq[0]]-2*vect[deq[0]+1]), deq.pop_front();
		dp[i]=min(mn+2*vect[i], deq.size()?dp[deq[0]]+t:LLONG_MAX/2);
		while (deq.size()&&dp[deq.back()]>dp[i])deq.pop_back();
		deq.pb(i);
	}
	cout<<e+dp[n];
}
