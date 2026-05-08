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

//start at i, time t_i -> eat j at j-i+t_i
//keep pq of -i+t_i, store kth largest val

const LL MAXN=5e5+5;
vector<LL> v[MAXN];

signed main(){
	FAST;
	LL n,r,k; cin>>n>>r>>k;
	FOR(i,r){
		LL p,t; cin>>p>>t;
		v[p].push_back(t);
	}
	
	priority_queue<LL> pq;
	FR(i,1,n+1){
		FOR(j,SZ(v[i])) pq.push(-i+v[i][j]);
		while (SZ(pq)>k) pq.pop();
		if (SZ(pq)<k) cout<<-1<<" ";
		else cout<<i+pq.top()<<" ";
	}
	return 0;
}