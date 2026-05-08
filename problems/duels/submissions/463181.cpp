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
	int n, m;
	cin>>n>>m;
	vector<pii> vect(n);
	vector<int> ans(m+1, 0), add(m+1, 0), del(m+1, 0);
	for (int i=0; i<n; ++i)cin>>vect[i].fi;
	for (int i=0; i<n; ++i)cin>>vect[i].se;
	sort(vect.begin(), vect.end());
	for (int i=0, mn=INT_MAX/2, p=0; i<n; ++i){
		while (p<n&&vect[p].fi<vect[i].fi)mn=min(mn, vect[p].se), ++p;
		ans[m]+=vect[i].se*vect[i].fi;
		int k=min(m, vect[i].se-mn);
		if (k<=0)continue;
		ans[k]-=vect[i].se*vect[i].fi-vect[i].fi*mn;
		add[k]+=vect[i].fi*k;
		del[k-1]+=vect[i].fi;
	}
	for (int i=m-1; i>=1; --i)ans[i]+=ans[i+1], del[i]+=del[i+1];
	for (int i=m, c=0; i>=1; --i)c+=add[i]-del[i], ans[i]+=c;
	for (int i=1; i<=m; ++i)cout<<ans[i]<<" ";
}
