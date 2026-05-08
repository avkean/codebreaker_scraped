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

struct wavelet_tree{//1 indexed
	int s, e, m;
	wavelet_tree *left, *right;
	vector<int> b;
	
	wavelet_tree(vector<int> vect, int x, int y){
		s=x, e=y, m=(s+e)/2;
		if (s==e||vect.empty())return;
		b.resize(vect.size()+1, 0);
		vector<int> l, r;
		for (int i=0; i<vect.size(); ++i){
			b[i+1]=b[i];
			if (vect[i]<=m)++b[i+1], l.pb(vect[i]);
			else r.pb(vect[i]);
		}
		left = new wavelet_tree(l, s, m);
		right = new wavelet_tree(r, m+1, e);
	}
	int lte(int l, int r, int k){
		if (l>r||k<s)return 0;
		if (e<=k)return r-l+1;
		return left->lte(b[l-1]+1, b[r], k)+right->lte(l-b[l-1], r-b[r], k);
	}
}*wt;

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n, ans=0;
	cin>>n;
	vector<int> vect(n+1), minl(n);
	map<int, int> prev, front;
	for (int i=1; i<=n; ++i)cin>>vect[i], front[vect[i]]=n+1;
	for (int i=1; i<=n; ++i){
		minl[i-1]=prev[vect[i]]+1;
		prev[vect[i]]=i;
	}
	wt = new wavelet_tree(minl, *min_element(minl.begin(), minl.end()), *max_element(minl.begin(), minl.end()));
	for (int i=n; i>=1; --i){
		ans+=wt->lte(i+1, front[vect[i]]-1, i);
		front[vect[i]]=i;
	}
	cout<<ans;
}
