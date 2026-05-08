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

//make 6
//0,0,0,0,0,0,1 (32)
//1,1,1,1,1,1,0 (31)
//2,2,2,2,2,0,0 (30)
//4,4,4,4,0,0,0 (28)
//8,8,8,0,0,0,0 (24)
//16,16,0,0,0,0,0 (16)
//32,0,0,0,0,0,0 (0)

/*
bottom 1 sample tc
1,1,1,3,3,3 -> 30
0,1,1,1,3,3,3 -> 31
1,1,2,3,3,3 -> 32
0,1,1,2,3,3,3 -> 33
1,3,3,4 -> 34


0,1,0,2,0
1,1,0,2,0
0,0,1,2,0
1,0,1,2,0
0,1,1,2,0
1,1,1,2,0
0,0,0,0,1
*/

signed main(){
	FAST;
	LL t; cin>>t;
	while (t--){
		LL n; cin>>n;
		LL f[n];
		memset(f,0,sizeof(f));
		FOR(i,n) cin>>f[i];
		
		LL cur=1, val=0;
		for (int i=n-1; i>=0; i--){
			f[i]=min(cur,f[i]);
			val+=f[i]*(1LL<<i);
			cur+=cur-f[i];
		}
		cout<<(1LL<<n)-val<<"\n";
	}
	return 0;
}