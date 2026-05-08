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
#include <cassert>
#define SZ(x) (LL)(x.size())
#define FR(i,a,b) for(LL i=(a);i<(b);++i)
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
typedef std::pair<LD,LD> PLD;
using namespace std;

const LL MAXN=2e5+5;
vector<LL> a[MAXN];
LL id[MAXN], t[MAXN];
map<LL,LL> pos;

signed main(){
	FAST;
	LL n,m; cin>>n>>m;
	FR(i,1,m+1){
		LL s; cin>>s;
		FOR(j,s){
			LL x; cin>>x;
			a[i].push_back(x);
		}
	}
	
	queue<PLL> q;
	FR(i,1,m+1){
		t[i]=a[i][0];
		if (pos.count(t[i])) q.push(mp(pos[t[i]],i));
		pos[t[i]]=i;
	}
	
	while (!q.empty()){
		LL i1=q.front().A, i2=q.front().B;
		q.pop();
		id[i1]++;
		id[i2]++;
		
		if (id[i1]<SZ(a[i1])){
			t[i1]=a[i1][id[i1]];
			if (pos.count(t[i1])) q.push(mp(pos[t[i1]],i1));
			pos[t[i1]]=i1;
		}
		if (id[i2]<SZ(a[i2])){
			t[i2]=a[i2][id[i2]];
			if (pos.count(t[i2])) q.push(mp(pos[t[i2]],i2));
			pos[t[i2]]=i2;
		}
	}
	
	bool can=true;
	FR(i,1,m+1) if (id[i]!=SZ(a[i])) {can=false; break;}
	if (can) cout<<"Yes";
	else cout<<"No";
	return 0;
}