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
	int n, m, s, a, b, c;
	cin>>n>>m>>s;
	vector<pii> dj(n, mp(LLONG_MAX/2, LLONG_MAX/2));
	vector<int> dist(n, LLONG_MAX/4);
	vector<bool> visited(n, 0);
	vector<vector<pii> > graph(n);
	while (m--){
		cin>>a>>b>>c;
		graph[a].pb(mp(b, c));
		graph[b].pb(mp(a, c));
	}
	dj[s]=mp(0, 0);
	priority_queue<pair<pii, int>, vector<pair<pii, int> >, greater<pair<pii, int> > > pq;
	pq.push(mp(mp(0, 0), s));
	while (pq.size()){
		int node=pq.top().se;
		pq.pop();
		if (visited[node])continue;
		visited[node]=1;
		for (auto num:graph[node]){
			if (dj[node].fi+num.se<dj[num.fi].fi){
				dj[num.fi].fi=dj[node].fi+num.se;
				dj[num.fi].se=max(dj[node].se, num.se);
				pq.push(mp(dj[num.fi], num.fi));
			}
			else if (dj[node].fi+num.se==dj[num.fi].fi&&max(dj[node].se, num.se)<dj[num.fi].se){
				dj[num.fi].se=max(dj[node].se, num.se);
				pq.push(mp(dj[num.fi], num.fi));
			}
		}
	}
	visited.assign(n, 0);
	dist[s]=0;
	priority_queue<pii, vector<pii>, greater<pii> > pq2;
	pq2.push(mp(0, s));
	while (pq2.size()){
		int node=pq2.top().se;
		pq2.pop();
		if (visited[node])continue;
		visited[node]=1;
		for (auto num:graph[node])if (max(dist[node], num.se)<dist[num.fi]){
			dist[num.fi]=max(dist[node], num.se);
			pq2.push(mp(dist[num.fi], num.fi));
		}
	}
	for (int i=0; i<n; ++i)if (i!=s&&dist[i]==dj[i].se)cout<<i<<" ";
}