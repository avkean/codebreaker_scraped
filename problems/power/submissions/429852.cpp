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

string s;
vector<vector<int> > graph;
vector<int> dp;

pii dfs(int node, int par){
	int sum=0, mx=0, ans=0;
	for (auto num:graph[node]){
		if (num==par)continue;
		pii res=dfs(num, node);
		sum+=res.fi;
		mx=max(mx, res.fi);
		ans=max(ans, res.se);
	}
	if (s[node]=='1')return mp(max(1ll, sum-1), max(ans, max(sum-1, mx+1)));
	else return mp(sum, max(ans, sum));
}

int32_t main(){
	int n, a, b;
	cin>>n;
	graph.resize(n);
	dp.resize(n, 0);
	for (int i=1; i<n; ++i){
		cin>>a>>b;--a;--b;
		graph[a].pb(b);
		graph[b].pb(a);
	}
	cin>>s;
	cout<<dfs(0, -1).se;
}