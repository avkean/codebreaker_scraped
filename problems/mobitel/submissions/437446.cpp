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

const int MOD = 1e9+7;

int32_t main(){
	int n, m, k;
	cin>>n>>m>>k;--k;
	vector<int> temp(k+1), id(k+2);
	for (int i=1; i<=k+1; ++i)temp[i-1]=k/i;
	sort(temp.begin(), temp.end());
	temp.erase(unique(temp.begin(), temp.end()), temp.end());
	for (int i=0; i<temp.size(); ++i)id[temp[i]]=i;
	vector<vector<int> > vect(n+1, vector<int>(m+1)), dp(m+1, vector<int>(temp.size(), 0)), prev(m+1, vector<int>(temp.size(), 0));
	for (int i=1; i<=n; ++i)for (int j=1; j<=m; ++j)cin>>vect[i][j];
	dp[1][id[k/vect[1][1]]]=1;
	for (int i=1; i<=n; ++i, swap(dp, prev), dp.assign(m+1, vector<int>(temp.size(), 0)))for (int j=1+(i==1); j<=m; ++j)for (auto a:temp)dp[j][id[a/vect[i][j]]]=(dp[j][id[a/vect[i][j]]]+dp[j-1][id[a]]+prev[j][id[a]])%MOD;
	cout<<prev[m][0];
}
