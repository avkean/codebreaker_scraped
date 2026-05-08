#include <bits/stdc++.h>
#include "ants.h"
using namespace std;

#define pb push_back
#define all(x) (x).begin(),(x).end()

vector<pair<int,int>>adjlist[100000];
int p[17][100000];
int depth[100000];
int dist[100000];
long long fw[100001];
vector<pair<int,pair<int,int>>>edges;
pair<int,int>pos[100001];
int n,cur=1;
const int off=100000001;

void update(int x,int y,int v) {
	for(int tx=x;tx<=n;tx+=tx&(-tx)) {
		fw[tx]+=v;
	}
	for(int ty=y+1;ty<=n;ty+=ty&(-ty)) {
		fw[ty]-=v;
	}
}

long long sum(int x) {
	long long res=0;
	for(int tx=x;tx>0;tx-=tx&(-tx)) {
		res+=fw[tx];
	}
	return res;
}


void dfs(int x,int par,int d){
	pos[x].first=pos[x].second=cur;
	cur++;
	depth[x]=d;
	p[0][x]=par;
	for(auto i:adjlist[x]){
		if(i.first==par)continue;
		dist[i.first]=dist[x]+i.second;
		dfs(i.first,x,d+1);
		pos[x].second=pos[i.first].second;
	}
}

int LCA(int a,int b){
	if(depth[a]<depth[b])swap(a,b);
	for(int k=16;k>=0;k--){
		if(p[k][a]!=-1&&depth[p[k][a]]>=depth[b])a=p[k][a];
	}
	if(a==b)return a;
	for(int k=16;k>=0;k--){
		if(p[k][a]!=p[k][b]){
			a=p[k][a];b=p[k][b];
		}
	}
	return p[0][a];
}

void tree(int _N, int _E, int A[], int B[], int D[]) {
	n=_N;
    for(int i=0;i<_E;i++){
		adjlist[A[i]].pb({B[i],D[i]});
		adjlist[B[i]].pb({A[i],D[i]});
		edges.pb({A[i],{B[i],D[i]}});
	}
	dfs(0,-1,1);
	for(int k=1;k<17;k++){
		for(int i=0;i<n;i++){
			if(p[k-1][i]!=-1)p[k][i]=p[k-1][p[k-1][i]];
			else p[k][i]=-1;
		}
	}
}

void adjust(int e, int v) {
    if(edges[e].first==p[0][edges[e].second.first]){
		update(pos[edges[e].second.first].first,pos[edges[e].second.first].second,-edges[e].second.second);
		update(pos[edges[e].second.first].first,pos[edges[e].second.first].second,v);
	}else{
		update(pos[edges[e].first].first,pos[edges[e].first].second,-edges[e].second.second);
		update(pos[edges[e].first].first,pos[edges[e].first].second,v);
	}
	edges[e].second.second=v;
}

void safe(int e) {
    if(edges[e].first==p[0][edges[e].second.first]){
		update(pos[edges[e].second.first].first,pos[edges[e].second.first].second,off);
	}else{
		update(pos[edges[e].first].first,pos[edges[e].first].second,off);
	}
}

void dangerous(int e) {
    if(edges[e].first==p[0][edges[e].second.first]){
		update(pos[edges[e].second.first].first,pos[edges[e].second.first].second,-off);
	}else{
		update(pos[edges[e].first].first,pos[edges[e].first].second,-off);
	}
}

int energy(int x, int y) {
    int lca=LCA(x,y);
    long long left=dist[x]-dist[lca]+sum(pos[x].first)-sum(pos[lca].first);
    long long right=dist[y]-dist[lca]+sum(pos[y].first)-sum(pos[lca].first);
    if(left<0||right<0)return 0;
    else return right-left;
}