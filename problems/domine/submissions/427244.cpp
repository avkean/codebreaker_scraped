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
#include <iostream>
#include <unordered_map>
#include <cmath>
#include <cctype>
#include <bitset>
#include <iomanip>
#include <cstring>
using namespace std;

#define int long long
#define pii pair<int, int>
#define mp make_pair
#define pb push_back
#define fi first
#define se second

int32_t main(){
	int n, k, ans=LLONG_MIN/2;
	cin>>n>>k;
	vector<vector<int> > vect(n, vector<int>(3));
	vector<vector<vector<int> > > dp(n, vector<vector<int> >(k+1, vector<int>(8, LLONG_MIN/2)));
	for (int i=0; i<n; ++i)for (int j=0; j<3; ++j)cin>>vect[i][j];
	for (int i=0; i<n; ++i)for (int j=0; j<8; ++j)dp[i][0][j]=0;
	for (int i=0; i<n; ++i)for (int j=1; j<=k; ++j)for (int mask=0; mask<8; ++mask){
		if ((mask&1)&&(mask&2))dp[i][j][mask]=max(dp[i][j][mask], dp[i][j-1][mask-3]+vect[i][0]+vect[i][1]);
		if ((mask&2)&&(mask&4))dp[i][j][mask]=max(dp[i][j][mask], dp[i][j-1][mask-6]+vect[i][1]+vect[i][2]);
		if (!i)continue;
		for (int mask2=0; mask2<8; ++mask2){
			int c=0, count=0;
			bool can=1;
			for (int l=0; l<3; ++l){
				if ((mask&(1<<l))&&(mask2&(1<<l)))can=0;
				else if (mask&(1<<l))++c, count+=vect[i][l]+vect[i-1][l];
			}
			if (can&&j-c>=0)dp[i][j][mask]=max(dp[i][j][mask], dp[i-1][j-c][mask2]+count);
		}
	}
	for (int i=0; i<8; ++i)ans=max(ans, dp[n-1][k][i]);
	cout<<ans;
}
