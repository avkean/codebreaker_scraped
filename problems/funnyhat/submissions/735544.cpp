#include "funnyhat.h"
#include <bits/stdc++.h>
using namespace std;

#define pii pair<int, int>
#define mp make_pair
#define pb push_back
#define fi first
#define se second

vector<int> sz;
vector<bool> ban;
vector<vector<int> > graph;

int dfs_size(int node){
	sz[node]=1;
	for (auto num:graph[node])if (!ban[num])sz[node]+=dfs_size(num);
	return sz[node];
}

int centroidfind(int node, int size){
	for (auto num:graph[node])if (!ban[num]&&sz[num]>size/2)return centroidfind(num, size);
	return node;
}

int find_hat(int n, vector<int> vect){
	int root, c;
	sz.resize(n, 0);
	ban.resize(n, 0);
	graph.resize(n);
	vector<int> l(n, -1), r(n, -1);
	stack<int> st;
	for (int i=0; i<n; ++i){
		while (st.size()&&vect[st.top()]<vect[i])r[st.top()]=i, st.pop();
		if (st.size())l[i]=st.top();
		st.push(i);
	}
	for (int i=0; i<n; ++i){
		if (l[i]==-1&&r[i]==-1)root=i;
		else if (l[i]==-1)graph[r[i]].pb(i);
		else if (r[i]==-1)graph[l[i]].pb(i);
		else if (vect[l[i]]<vect[r[i]])graph[l[i]].pb(i);
		else graph[r[i]].pb(i);
	}
	while (sz[root]!=1){
		c=centroidfind(root, dfs_size(root));
		pii best=mp(sz[root]-sz[c], c);
		for (auto num:graph[c])if (!ban[num])best=max(best, mp(sz[num], num));
		if (see_hat(best.se))root=best.se;
		else ban[best.se]=1;
	}
	return root;
}