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

int n;
vector<pii> par;
vector<bool> visited, ans;
vector<vector<pii> > graph;

int32_t main(){
	int m, a, b;
	cin>>n>>m;
	graph.resize(n+1);
	par.resize(n+1);
	ans.resize(m, 0);
	visited.resize(n+1, 0);
	for (int i=0; i<m; ++i){
		cin>>a>>b;
		graph[a].pb(mp(b, i));
		graph[b].pb(mp(a, i));
	}
	queue<int> q;
	q.push(1);
	while (!q.empty()){
		int cnode=q.front();
		q.pop();
		visited[cnode]=1;
		for (auto num:graph[cnode])if (!visited[num.fi])visited[num.fi]=1, par[num.fi]=mp(cnode, num.se), q.push(num.fi);
	}
	if (!visited[n]){cout<<"IMPOSSIBLE"; return 0;}
	int c=n;
	bool flag=0;
	while (c!=1){
		int temp=par[c].fi;
		for (auto num:graph[temp])ans[num.se]=flag^(num.se==par[c].se);
		flag^=1;
		c=temp;
	}
	for (int i=0; i<m; ++i)cout<<(ans[i]?'R':'B');
}
