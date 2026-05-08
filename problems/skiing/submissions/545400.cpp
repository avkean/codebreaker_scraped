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
#include <random>
#include <fstream>
using namespace std;

#define int long long
#define pii pair<int, int>
#define mp make_pair
#define pb push_back
#define fi first
#define se second

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n, m, a, b, ans=0;
	cin>>n>>m;
	vector<bool> visited(n+1, 0);
	vector<int> vect(n+1), dj(n+1, LLONG_MIN/2);
	vector<vector<pii> > graph(n+1);
	for (int i=1; i<=n; ++i)cin>>vect[i];
	while (m--){
		cin>>a>>b;
		graph[a].pb(mp(b, max(0ll, vect[b]-vect[a])));
		graph[b].pb(mp(a, max(0ll, vect[a]-vect[b])));
	}
	priority_queue<pii> pq;
	dj[1]=vect[1];
	pq.push(mp(dj[1], 1));
	while (pq.size()){
		int node=pq.top().se;
		pq.pop();
		if (visited[node])continue;
		visited[node]=1;
		for (auto num:graph[node])if (!visited[num.fi]&&dj[node]-num.se>dj[num.fi]){
			dj[num.fi]=dj[node]-num.se;
			pq.push(mp(dj[num.fi], num.fi));
		}
	}
	for (int i=1; i<=n; ++i)ans=max(ans, dj[i]-vect[i]);
	cout<<ans;
}

