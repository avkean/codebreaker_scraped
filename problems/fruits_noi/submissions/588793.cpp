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

struct trio{
	int c, t, x;
};

vector<int> psum;

int eval(trio a, int x, int v){
	if (x>=psum.size())return a.c;
	return a.c+psum[v]-psum[max(a.t, v+a.x-x)];
}

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n, m=0, k=0;
	cin>>n;
	deque<trio> deq(1, {0, 0, 0});
	vector<bool> fixed(n+1, 0), take(n+1, 1);
	vector<int> a(n+1, 0), c(n+1, 0), free, id(n+1), taste(n+1), cost(n+1), ans(n+1);
	for (int i=1; i<=n; ++i){
		cin>>a[i];
		if (a[i]!=-1)fixed[a[i]]=1;
	}
	for (int i=1; i<=n; ++i){
		cin>>c[i];
		if (!fixed[i])free.pb(i), ++m;
	}
	for (int i=1, mx=0, p=0; i<=n; ++i){
		if (a[i]==-1)mx=max(mx, free[p]), ++p;
		else{
			if (a[i]<mx)c[a[i]]=0, a[i]=0, take[i]=0;
			else mx=a[i];
		}
	}
	for (int i=1, p=0, p2=0; i<=n; ++i){
		if (a[i]==-1)++p2;
		else if (a[i]){
			while (p<m&&free[p]<a[i])++p;
			id[k]=p2;
			taste[k]=p;
			cost[k]=c[a[i]];
			++k;
		}
	}
	psum.resize(m+1, 0);
	for (int i=1; i<=m; ++i)psum[i]=c[free[i-1]]+psum[i-1];
	for (int i=1, s=1, p=0; i<=m+1; ++i){
		while (p<k&&id[p]<i){
			deq.push_front({LLONG_MAX/2, m+1, i-1});
			int mx=0;
			while (deq.size()>1){
				trio l=deq[deq.size()-2], r=deq.back();
				if (taste[p]>=l.t-l.x+i-2)mx=max(mx, eval(r, i-1, l.t-l.x+i-2)), deq.pop_back();
				else break;
			}
			if (taste[p]>=deq.back().t)mx=max(mx, eval(deq.back(), i-1, taste[p]));
			trio nv={mx+cost[p], taste[p], id[p]};
			while (deq.size()>1){
				trio l=deq[deq.size()-2], r=deq.back();
				if (eval(r, i-1, l.t-l.x+i-2)<=nv.c)deq.pop_back();
				else{
					int low=r.t-r.x+i-3, high=l.t-l.x+i-1;
					while (low+1<high){
						int mid=(low+high)/2;
						if (eval(r, i-1, mid)<=nv.c)low=mid;
						else high=mid;
					}
					deq.back().t+=low-(r.t-r.x+i-2);
					break;
				}
			}
			deq.push_back(nv);
			deq.pop_front();
			ans[s]=eval(deq[0], i-1, m);
			++p;
			++s;
		}
		if (i!=m+1){
			while (deq.size()>1){
				if (eval(deq[0], i, m)<=eval(deq[1], i, m))deq.pop_front();
				else break;
			}
			if (deq.back().t>i)deq.push_back({deq.back().c, deq.back().t, i});
			ans[s]=eval(deq[0], i, m);
			++s;
		}
	}
	for (int i=1, p=0; i<=n; ++i)p+=take[i], cout<<ans[p]<<" ";
}
