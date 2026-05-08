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

vector<vector<int> > psum;

int sum(int a, int b, int c, int d){
	return psum[c][d]-psum[c][b-1]-psum[a-1][d]+psum[a-1][b-1];
}

int32_t main(){
	int n, m, k, ans=LLONG_MIN/2;
	cin>>n>>m>>k;
	psum.resize(n+1, vector<int>(m+1, 0));
	vector<vector<vector<int> > > left(n+1, vector<vector<int> >(n+1, vector<int>(m+2, LLONG_MIN/10))), right(n+1, vector<vector<int> >(n+1, vector<int>(m+2, LLONG_MIN/10)));
	vector<vector<vector<int> > > top(m+1, vector<vector<int> >(m+1, vector<int>(n+2, LLONG_MIN/10))), down(m+1, vector<vector<int> >(m+1, vector<int>(n+2, LLONG_MIN/10)));
	for (int i=1; i<=n; ++i)for (int j=1; j<=m; ++j)cin>>psum[i][j], psum[i][j]+=psum[i][j-1];
	for (int i=1; i<=n; ++i)for (int j=1; j<=m; ++j)psum[i][j]+=psum[i-1][j];
	for (int i=1; i<=n; ++i)for (int j=i; j<=n; ++j)for (int p=1, c=0; p<=m; ++p){
		c+=sum(i, p, j, p);
		left[i][j][p]=max({left[i][j][p], c, left[i][j][p-1]});
		c=max(c, 0ll);
	}
	for (int i=1; i<=n; ++i)for (int j=i; j<=n; ++j)for (int p=m, c=0; p>=1; --p){
		c+=sum(i, p, j, p);
		right[i][j][p]=max({right[i][j][p], c, right[i][j][p+1]});
		c=max(c, 0ll);
	}
	for (int i=1; i<=m; ++i)for (int j=i; j<=m; ++j)for (int p=1, c=0; p<=n; ++p){
		c+=sum(p, i, p, j);
		top[i][j][p]=max({top[i][j][p], c, top[i][j][p-1]});
		c=max(c, 0ll);
	}
	for (int i=1; i<=m; ++i)for (int j=i; j<=m; ++j)for (int p=n, c=0; p>=1; --p){
		c+=sum(p, i, p, j);
		down[i][j][p]=max({down[i][j][p], c, down[i][j][p+1]});
		c=max(c, 0ll);
	}
	for (int p=1; p<=m; ++p)for (int i=1; i<=n; ++i)for (int j=1; j+i<=n; ++j){
		left[j][j+i][p]=max({left[j][j+i][p], left[j+1][j+i][p], left[j][j+i-1][p]});
		right[j][j+i][p]=max({right[j][j+i][p], right[j+1][j+i][p], right[j][j+i-1][p]});
	}
	for (int p=1; p<=n; ++p)for (int i=1; i<=m; ++i)for (int j=1; j+i<=m; ++j){
		top[j][j+i][p]=max({top[j][j+i][p], top[j+1][j+i][p], top[j][j+i-1][p]});
		down[j][j+i][p]=max({down[j][j+i][p], down[j+1][j+i][p], down[j][j+i-1][p]});
	}
	if (k==1)ans=left[1][n][m];
	else if (k==2){
		for (int i=1; i<n; ++i)ans=max(ans, top[1][m][i]+down[1][m][i+1]);
		for (int i=1; i<m; ++i)ans=max(ans, left[1][n][i]+right[1][n][i+1]);
	}
	else{
		for (int i=1; i<n; ++i)for (int j=1; j<m; ++j)ans=max({ans, top[1][m][i]+left[i+1][n][j]+right[i+1][n][j+1], down[1][m][i+1]+left[1][i][j]+right[1][i][j+1]});
		for (int i=1; i<m; ++i)for (int j=1; j<n; ++j)ans=max({ans, left[1][n][i]+top[i+1][m][j]+down[i+1][m][j+1], right[1][n][i+1]+top[1][i][j]+down[1][i][j+1]});
		for (int i=1; i<n-1; ++i)for (int j=i+1; j<n; ++j)ans=max(ans, left[1][i][m]+left[i+1][j][m]+left[j+1][n][m]);
		for (int i=1; i<m-1; ++i)for (int j=i+1; j<m; ++j)ans=max(ans, top[1][i][n]+top[i+1][j][n]+top[j+1][m][n]);
		
	}
	cout<<ans;
}