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
#include <chrono>
#include <fstream>
using namespace std;

#define int long long
#define pii pair<int, int>
#define mp make_pair
#define pb push_back
#define fi first
#define se second

int ans=0;
vector<int> vect, offset;
vector<vector<int> > graph;
vector<vector<pii> > s;

void dfs(int node){
	for (auto num:graph[node])dfs(num);
	if (graph[node].size()==1){
		ans+=3;
		swap(offset[node], offset[graph[node][0]]);
		swap(s[node], s[graph[node][0]]);
	}
	else if (graph[node].size()){
		int a=graph[node][0], b=graph[node][1], res=0;
		for (int i=0; i<min(s[a].size(), s[b].size()); ++i)res=max(res, (s[a][s[a].size()-i-1].se+offset[a]-s[b][s[b].size()-i-1].fi-offset[b])/2);
		if (s[a].size()>s[b].size()){
			swap(s[a], s[node]);
			offset[node]=offset[a]-res-1;
			for (int i=0; i<s[b].size(); ++i)s[node][s[node].size()-i-1].se=s[b][s[b].size()-i-1].se+offset[b]+res+1-offset[node];
		}
		else{
			swap(s[b], s[node]);
			offset[node]=offset[b]+res+1;
			for (int i=0; i<s[a].size(); ++i)s[node][s[node].size()-i-1].fi=s[a][s[a].size()-i-1].fi+offset[a]-res-1-offset[node];
		}
		ans+=2*res+6;
	}
	s[node].pb(mp(-(vect[node]-1)/2-1-offset[node], vect[node]/2+1-offset[node]));
}

int32_t main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int n, a;
	string ss;
	cin>>n;
	s.resize(n+1);
	offset.resize(n+1, 0);
	graph.resize(n+1);
	vect.resize(n+1);
	for (int i=1; i<=n; ++i){
		cin>>ss;
		vect[i]=ss.size();
		if (i!=1)cin>>a, graph[a].pb(i);
		ans+=vect[i]*3+6;
	}
	dfs(1);
	cout<<ans;
}