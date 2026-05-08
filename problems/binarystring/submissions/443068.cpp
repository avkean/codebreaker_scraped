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

int n, m;
string s, ans;
vector<vector<int> > dp, dp2;

int mx(int i, bool t){
	if (i==n)return 0;
	if (dp[i][t]!=-1)return dp[i][t];
	if (s[i]=='?')return dp[i][t]=max(mx(i+1, 0)+t, mx(i+1, 1)+!t);
	return dp[i][t]=mx(i+1, s[i]-'0')+(t!=s[i]-'0');
}

int mn(int i, bool t){
	if (i==n)return 0;
	if (dp2[i][t]!=-1)return dp2[i][t];
	if (s[i]=='?')return dp2[i][t]=min(mn(i+1, 0)+t, mn(i+1, 1)+!t);
	return dp2[i][t]=mn(i+1, s[i]-'0')+(t!=s[i]-'0');
}

bool can(char t){
	if (s[0]!='?'&&s[0]!=t)return 0;
	ans=t;
	int c=m;
	for (int i=1; i<n; ++i){
		if (s[i]=='?'){
			if (mn(i+1, 0)<=c-(ans[i-1]-'0')&&c-(ans[i-1]-'0')<=mx(i+1, 0))ans+='0', c-=(ans[i-1]-'0');
			else ans+='1', c-=!(ans[i-1]-'0');
		}
		else ans+=s[i], c-=(ans[i]!=ans[i-1]);
	}
	return !c;
}

int32_t main(){
	cin>>n>>m>>s;
	dp.resize(n, vector<int>(2, -1));
	dp2.resize(n, vector<int>(2, -1));
	if (can('0'))cout<<ans;
	else if (can('1'))cout<<ans;
	else cout<<-1;
}