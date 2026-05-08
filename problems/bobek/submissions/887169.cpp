#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <algorithm>
#include <cmath>
#include <cstring>
#include <iostream>
#include <iomanip>
#include <limits.h>
#include <set>
#include <string>
#include <queue>
#include <stack>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <deque>
#include <map>
#include <chrono>
#include <random>
#include <bitset>
#include <tuple>
#define SZ(x) int(x.size())
#define FR(i,a,b) for(int i=(a);i<(b);++i)
#define FOR(i,n) FR(i,0,n)
#define FAST ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define A first
#define B second
#define mp(a,b) make_pair(a,b)
typedef long long LL;
typedef long double LD;
typedef unsigned long long ULL;
typedef unsigned __int128 U128;
typedef __int128 I128;
typedef std::pair<int,int> PII;
typedef std::pair<LL,LL> PLL;
using namespace std;

//div and conquer?
LL a[40],n,m;
vector<LL> build(LL k, LL off){
	vector<LL> ans;
	for (LL msk=0; msk<(1LL<<k); msk++){
		LL cur=0;
		FOR(j,k) if (msk&(1LL<<j)) cur+=a[j+off];
		if (cur<=m) ans.push_back(cur);
	}
	sort(ans.begin(),ans.end());
	return ans;
}

signed main(){
	FAST;
	cin>>n>>m;
	FOR(i,n) cin>>a[i];
	vector<LL> v1=build(n/2, 0);
	vector<LL> v2=build(n-n/2, n/2);
	
	LL res=0;
	FOR(i,SZ(v1)){
		LL x=v1[i];
		res+=upper_bound(v2.begin(), v2.end(), m-x)-v2.begin();
	}
	cout<<res;
	return 0;
}