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
	int n, m, s, t, a, b, c;
	cin>>n>>m>>s>>t;
	if (s==t){
		cout<<0;
		return 0;
	}
	vector<int> dist(n+1, LLONG_MAX/2), ans(n+1, LLONG_MAX/2), val(n+1, LLONG_MAX/2);
	vector<vector<pii> > graph(n+1);
	while (m--){
		cin>>a>>b>>c;
		graph[a].pb(mp(b, c));
		graph[b].pb(mp(a, c));
	}
	queue<int> q;
	dist[t]=0;
	q.push(t);
	while (q.size()){
		int node=q.front();
		q.pop();
		for (auto num:graph[node])if (dist[node]+1<dist[num.fi])dist[num.fi]=dist[node]+1, q.push(num.fi);
	}
	if (dist[s]==LLONG_MAX/2){
		cout<<-1;
		return 0;
	}
	q.push(s);
	while (q.size()){
		int node=q.front();
		q.pop();
		if (val[node]>ans[dist[node]])continue;
		for (auto num:graph[node])if (dist[node]==dist[num.fi]+1&&val[num.fi]>num.se){
			val[num.fi]=num.se;
			q.push(num.fi);
			ans[dist[num.fi]]=min(ans[dist[num.fi]], num.se);
		}
	}
	for (int i=dist[s]-1; i>=0; --i)cout<<ans[i];
}