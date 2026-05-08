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
using namespace std;
 
#define int long long
#define pb push_back
#define mp make_pair
#define pii pair<int, int>
#define fi first
#define se second

int dy[4]={0, 0, -1, 1};
int dx[4]={1, -1, 0, 0};
 
int32_t main(){
	int n, x1, y1, x2, y2;
	cin>>n>>x1>>y1>>x2>>y2;--x1, --x2, --y1, --y2;
	vector<vector<int> > graph(n, vector<int>(n)), dj(n, vector<int>(n, LLONG_MAX/2));
	vector<vector<bool> > visited(n, vector<bool>(n, 0));
	for (int i=0; i<n; ++i)for(int j=0; j<n; ++j)cin>>graph[i][j];
	if (graph[y1][x1]==-1||graph[y2][x2]==-1){cout<<-1;return 0;}
	priority_queue<pair<int, pii>, vector<pair<int, pii> >, greater<pair<int, pii> > > pq;
	dj[y1][x1]=graph[y1][x1];
	pq.push(mp(0, mp(y1, x1)));
	while (!pq.empty()){
		int y=pq.top().se.fi, x=pq.top().se.se;
		pq.pop();
		if (visited[y][x])continue;
		visited[y][x]=1;
		for (int i=0; i<4; ++i){
			int ny=y+dy[i], nx=x+dx[i];
			if (ny<0||ny>=n||nx<0||nx>=n||visited[ny][nx]||graph[ny][nx]==-1||dj[ny][nx]<dj[y][x]+graph[ny][nx])continue;
			dj[ny][nx]=dj[y][x]+graph[ny][nx];
			pq.push(mp(dj[ny][nx], mp(ny, nx)));
		}
	}
	cout<<(dj[y2][x2]==LLONG_MAX/2?-1:dj[y2][x2]);
}
