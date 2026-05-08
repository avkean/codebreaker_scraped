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
#include <nmmintrin.h>
using namespace std;

#define int long long
#define pb push_back
#define mp make_pair
#define pii pair<int, int>
#define fi first
#define se second

string s;
vector<int> vect;
vector<vector<vector<int> > > dp;

int cookie(int len, int l, int r){
	if (l>r)return 0;
	if (dp[len][l][r]!=-1)return dp[len][l][r];
	int res=vect[len]+cookie(0, l+1, r);
	for (int i=l+1; i<=r; ++i)if (s[i]==s[l])res=max(res, cookie(0, l+1, i-1)+cookie(len+1, i, r));
	return dp[len][l][r]=res;
}

int32_t main(){
	int n;
	cin>>n>>s;
	vect.resize(n);
	dp.resize(n, vector<vector<int> >(n, vector<int>(n, -1)));
	for (int i=0; i<n; ++i)cin>>vect[i];
	cout<<cookie(0, 0, n-1);
}
