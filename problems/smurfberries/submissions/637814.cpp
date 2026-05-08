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

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n, m, temp, die=0;
	cin>>n>>m>>temp>>temp;
	if (!m){
		cout<<n;
		return 0;
	}
	vector<int> a(n), b(m), t(m, LLONG_MAX/2), go(n);
	for (int i=0; i<n; ++i)cin>>a[i];
	for (int i=0; i<m; ++i)cin>>b[i];
	for (int i=0; i<n; ++i){
		int l=lower_bound(b.begin(), b.end(), a[i])-b.begin()-1, r=l+1, dl=LLONG_MAX/2, dr=LLONG_MAX/2;
		if (l!=-1)dl=a[i]-b[l];
		if (r!=m)dr=b[r]-a[i];
		if (dl<dr)go[i]=l, t[l]=min(t[l], dl);
		else if (dl>dr)go[i]=r, t[r]=min(t[r], dr);
		else if ((l!=-1&&dl==t[l])||(t[l]==LLONG_MAX/2))go[i]=l, t[l]=min(t[l], dl);
		else go[i]=r, t[r]=min(t[r], dr);
	}
	for (int i=0; i<n; ++i)if (abs(a[i]-b[go[i]])>t[go[i]])++die;
	cout<<die;
}