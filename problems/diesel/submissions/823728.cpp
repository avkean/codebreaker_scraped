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
#define SZ(x) int(x.size())
#define FR(i,a,b) for(int i=(a);i<(b);++i)
#define FOR(i,n) FR(i,0,n)
#define FAST ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define A first
#define B second
#define mp(a,b) make_pair(a,b)
typedef long long LL;
typedef long double LD;
typedef std::pair<int,int> PII;
typedef std::pair<LL,LL> PLL;
using namespace std;

/*
4 4
100 200 100 0
400 300 100 200
200 300 500 500
400 400 300 600
*/

LL grid[4004][4004];
LL f[4004][4004];
bool vis[4004][4004];
LL X,Y;
vector<PLL> d;

bool valid(LL x, LL y){
 return (x>=0 && x<X && y>=0 && y<Y);
}

LL dijkstra(LL m, LL n){
	priority_queue<pair<LL,PLL>, vector<pair<LL,PLL> >, less<pair<LL, PLL> > > pq;
	memset(f,-1,sizeof(f));
	pq.push(mp(25000, mp(0,0)));
	f[0][0]=25000;
	while (!pq.empty()){
		LL a=pq.top().A;
		PLL c=pq.top().B;
		pq.pop();
		
		if (a!=f[c.A][c.B]) continue;
		for (PLL k:d){
			PLL t=c;
			t.A+=k.A; t.B+=k.B;
			if (!valid(t.A,t.B)) continue;
			LL temp;
			if (grid[t.A][t.B]<=grid[c.A][c.B]) temp=a-10;
			else temp=(a-10)-4*((grid[t.A][t.B]-grid[c.A][c.B])/100)*((a+8000)/1000);
			if (temp<0) continue;
			if (f[t.A][t.B]==-1 || f[t.A][t.B]<temp){
				f[t.A][t.B]=temp;
				pq.push(mp(temp, mp(t.A,t.B)));
			}
		}
	}
	return f[m-1][n-1];
}

signed main(){
	FAST;
	d.push_back(mp(0,1));
	d.push_back(mp(0,-1));
	d.push_back(mp(1,0));
	
	cin>>X>>Y;
	FOR(i,X) FOR(j,Y) cin>>grid[i][j];
	cout<<dijkstra(X,Y);
	return 0;
}