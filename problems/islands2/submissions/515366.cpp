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

int res=0;
vector<vector<pii> > graph;
vector<bool> visited;
vector<pii> cycle, nx;

int dfs(int node){
	if (visited[node])return node;
	visited[node]=1;
	int temp=dfs(nx[node].fi);
	if (temp){
		cycle.pb(nx[node]);
		if (node==temp)return 0;
		return temp;
	}
	visited[node]=0;
	return 0;
}

int dfs2(int node){
	visited[node]=1;
	int mx=0;
	for (auto num:graph[node])if (!visited[num.fi]){
		int temp=num.se+dfs2(num.fi);
		res=max(res, temp+mx);
		mx=max(mx, temp);
	}
	return mx;
}

int32_t main(){
	int n, ans=0;
	cin>>n;
	graph.resize(n+1);
	visited.resize(n+1, 0);
	nx.resize(n+1);
	for (int i=1; i<=n; ++i){
		cin>>nx[i].fi>>nx[i].se;
		graph[nx[i].fi].pb(mp(i, nx[i].se));
	}
	for (int i=1; i<=n; ++i)if (!visited[i]){
		cycle.clear();
		res=0;
		dfs(i);
		int s=cycle.size();
		reverse(cycle.begin(), cycle.end());
		vector<int> psum(s, 0);
		for (int j=s-1; j>0; --j)swap(cycle[j], cycle[j-1]);
		psum[0]=cycle[0].se;
		for (int j=1; j<s; ++j)psum[j]=psum[j-1]+cycle[j].se;
		int mx1=LLONG_MIN/2, mx2=LLONG_MIN/2;
		for (int j=0; j<s; ++j){
			int val=dfs2(cycle[j].fi);
			res=max(res, val+max(mx1+psum[j], mx2+psum[s-1]-psum[j]));
			mx1=max(mx1, val-psum[j]);
			mx2=max(mx2, val+psum[j]);
		}
		ans+=res;
	}
	cout<<ans;
}

