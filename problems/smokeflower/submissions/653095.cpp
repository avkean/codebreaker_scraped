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

struct wavelet_tree{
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
	int mte(int l, int r, int k){
		if (l>r||k>e)return 0;
		if (k<=s)return r-l+1;
		return left->mte(b[l-1]+1, b[r], k)+right->mte(l-b[l-1], r-b[r], k);
	}
}*wt;

int ans=0;
vector<int> vect, temp, ll, rr;

void dnc(int l, int r, int optl, int optr){
	if (l>r)return;
	int m=(l+r)/2, opt, best=LLONG_MIN/2;
	for (int i=optl; i<=optr; ++i){
		if (ll[i]>rr[m])break;
		int res=2*wt->mte(ll[i], rr[m], vect[rr[m]]+1)-2*wt->mte(ll[i], rr[m], vect[ll[i]]);
		if (res>best)best=res, opt=i;
	}
	ans=max(ans, best);
	dnc(l, m-1, optl, opt);
	dnc(m+1, r, opt, optr);
}

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n;
	cin>>n;
	vect.resize(n+1);
	for (int i=1; i<=n; ++i)cin>>vect[i], temp.pb(vect[i]);
	for (int i=1, mx=0; i<=n; ++i)if (mx<vect[i])mx=vect[i], ll.pb(i);
	for (int i=n, mn=LLONG_MAX/2; i>=1; --i)if (mn>vect[i])mn=vect[i], rr.pb(i);
	reverse(rr.begin(), rr.end());
	wt = new wavelet_tree(temp, 1, n);
	dnc(0, rr.size()-1, 0, ll.size()-1);
	for (int i=1; i<=n; ++i)ans-=wt->mte(1, i-1, vect[i]+1);
	cout<<-ans;
}