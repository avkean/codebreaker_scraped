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
typedef std::pair<int,int> PII;
typedef std::pair<LL,LL> PLL;
using namespace std;

const LL MAXN=32;
char a[MAXN][MAXN], id[MAXN][MAXN];
LL dist[MAXN][MAXN][1LL<<10];
PLL d[4]={mp(0,1), mp(1,0), mp(0,-1), mp(-1,0)};
LL n, sx, sy, ex, ey;

void bfs(LL x, LL y){
	dist[x][y][0]=0;
	queue<pair<PLL,LL> > q;
	q.push(mp(mp(x,y),0));
	
	while(!q.empty()){
		x=q.front().A.A, y=q.front().A.B;
		LL msk=q.front().B;
		LL cd=dist[x][y][msk];
		q.pop();
		
		FOR(i,4){
			LL nx=x+d[i].A, ny=y+d[i].B, nmsk=msk;
			if (nx<0 || nx>=n|| ny<0 || ny>=n) continue;
			if (a[nx][ny]=='X') continue;

			if (a[nx][ny]=='F') nmsk|=(1LL<<id[nx][ny]);
			if (dist[nx][ny][nmsk]==-1){
				dist[nx][ny][nmsk]=cd+1;
				q.push(mp(mp(nx,ny),nmsk));
			}
		}
	}
}

signed main(){
	FAST;
	cin>>n;
	LL cnt=0;
	FOR(i,n) FOR(j,n){
		cin>>a[i][j];
		if (a[i][j]=='S') sx=i, sy=j;
		if (a[i][j]=='B') ex=i, ey=j;
		if (a[i][j]=='F'){
			id[i][j]=cnt;
			cnt++;
		}
	}
	memset(dist,-1,sizeof(dist));
	bfs(sx,sy);
	cout<<dist[ex][ey][(1LL<<cnt)-1];
	return 0;
}