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

const LL MAXN=5e5+5;
LL d[MAXN], f[MAXN], pd[MAXN], pf[MAXN], big[MAXN];
LL need[MAXN], gain[MAXN];
bool swop[MAXN];

signed main(){
	FAST;
	LL n,x; cin>>n>>x;
	FR(i,1,n+1){
		cin>>d[i];
		pd[i]=pd[i-1]+d[i];
	}
	FR(i,1,n+1){
		cin>>f[i];
		pf[i]=pf[i-1]+f[i];
	}
	FR(i,1,n/2+1) gain[i]=f[n+1-i]-f[i];
	FR(i,1,n+1) need[i]=pd[i]-pf[i-1];
	
	FR(i,1,n/2+1){
		big[i]=f[i];
		big[n+1-i]=f[n+1-i];
		if (big[i]<big[n+1-i]) swap(big[i],big[n+1-i]);
	}
	
	LL cur=x, ans=n;
	FR(i,1,n+1){
		cur+=big[i-1];
		if (pd[i]>cur){
			ans=i-1;
			break;
		}
	}
	cout<<ans<<" ";
	
	LL cnt=0, off=0;
	priority_queue<LL> pq;
	
	FR(i,1,n/2+1){
		if (gain[i]>0) pq.push(gain[i]);
		if (i<ans){
			while (!pq.empty() && need[i+1]>x+off){
				off+=pq.top();
				pq.pop();
				cnt++;
			}
		}
		
		if (n+1-i<=ans){
			while (!pq.empty() && need[n-i+1]>x+off){
				off+=pq.top();
				pq.pop();
				cnt++;
			}
		}
	}
	cout<<cnt;
	return 0;
}