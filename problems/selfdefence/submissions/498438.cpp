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
#define pii pair<int, int>
#define mp make_pair
#define pb push_back
#define fi first
#define se second

const int MOD = 1e9+7;

int32_t main(){
	int n, m, k;
	string s;
	cin>>n>>m>>k>>s;
	vector<int> a(n+2, 1), b(n+2, 1);
	vector<vector<vector<int> > > psum(n+2, vector<vector<int> >(k+2, vector<int>(2, 0))), diag(n+2, vector<vector<int> >(k+2, vector<int>(2, 0)));
	s="  "+s;
	for (int i=2; i<=n+1; ++i){
		a[i]=a[i-1];
		b[i]=b[i-1];
		if (s[i]=='A')a[i]=i;
		else if (s[i]=='B')b[i]=i;
	}
	diag[1][1][0]=diag[1][1][1]=psum[1][1][0]=psum[1][1][1]=1;
	int A=0, B=0;
	for (int i=2; i<=n+1; ++i){
		for (int j=1; j<=k+1; ++j){
			A=0, B=0;
			if (s[i]=='A'){
				int p=max(b[i-1], i-m+1)-1, p2=b[i-1]-1;
				A=(A+psum[i-1][j][1]-psum[p][j][1]+MOD)%MOD;
				if (j>=p-p2+1)A=(A+diag[p][j-1][1]-diag[p2][j-(p-p2)-1][1]+MOD)%MOD;
				else A=(A+diag[p][j-1][1])%MOD;
			}
			else if (s[i]=='B'){
				int p=max(a[i-1], i-m+1)-1, p2=a[i-1]-1;
				B=(B+psum[i-1][j][0]-psum[p][j][0]+MOD)%MOD;
				if (j>=p-p2+1)B=(B+diag[p][j-1][0]-diag[p2][j-(p-p2)-1][0]+MOD)%MOD;
				else B=(B+diag[p][j-1][0])%MOD;
			}
			else{
				int p=max(b[i-1], i-m+1)-1, p2=b[i-1]-1;
				A=(A+psum[i-1][j][1]-psum[p][j][1]+MOD)%MOD;
				if (j>=p-p2+1)A=(A+diag[p][j-1][1]-diag[p2][j-(p-p2)-1][1]+MOD)%MOD;
				else A=(A+diag[p][j-1][1])%MOD;
				p=max(a[i-1], i-m+1)-1, p2=a[i-1]-1;
				B=(B+psum[i-1][j][0]-psum[p][j][0]+MOD)%MOD;
				if (j>=p-p2+1)B=(B+diag[p][j-1][0]-diag[p2][j-(p-p2)-1][0]+MOD)%MOD;
				else B=(B+diag[p][j-1][0])%MOD;
			}
			psum[i][j][0]=(psum[i-1][j][0]+A)%MOD;
			psum[i][j][1]=(psum[i-1][j][1]+B)%MOD;
			diag[i][j][0]=(diag[i-1][j-1][0]+A)%MOD;
			diag[i][j][1]=(diag[i-1][j-1][1]+B)%MOD;
		}
	}
	cout<<(A+B)%MOD;
}
