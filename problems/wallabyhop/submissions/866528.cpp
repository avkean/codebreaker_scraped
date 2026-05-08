#include <cstdio>
#include <cstdlib>
#include <vector>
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

//to work: h_i-i=h_0 for everything in the range
//we can bsta
//how to find cost for a range?
//store: h_i-i, then to get h_0 for a range of length k starting from id, h_0 must be max(h_i-i)+id for id<=i<=id+k
//sum=((k+1)(h_0+h_0+k))/2

LL n,m;
const LL MAXN=1e5+5;
LL h[MAXN], pref[MAXN]; 

bool f(LL k){
	deque<LL> dq;
	FOR(i,k+1){
		LL val=h[i]-i;
		while(!dq.empty() && h[dq.back()]-dq.back()<=val) dq.pop_back();
		dq.push_back(i);
	}
	
	LL h0=h[dq[0]]-dq[0];
	LL mn=(k+1)*(2*h0+k)/2-pref[k];
	
	for (int i=1; i+k<n; i++){
		while (!dq.empty() && dq.front()<i) dq.pop_front();
		
		LL j=i+k;
		LL val=h[j]-j;
		while(!dq.empty() && h[dq.back()]-dq.back()<=val) dq.pop_back();
		dq.push_back(j);
		
		LL h0=h[dq[0]]-dq[0]+i;
		LL tmp=(k+1)*(2*h0+k)/2-(pref[i+k]-pref[i-1]);
		mn=min(mn,tmp);
	}
	if (mn<=m) return true;
	else return false;
}

signed main(){
	FAST;
	cin>>n>>m;
	FOR(i,n){
		cin>>h[i];
		if (i==0) pref[i]=h[i];
		else pref[i]=pref[i-1]+h[i];
	}
	
	LL lo=0, hi=n-1;
	while (lo<hi){
		LL mid=lo+(hi-lo+1)/2;
		if (f(mid)) lo=mid;
		else hi=mid-1;
	}
	cout<<lo;
	return 0;
}