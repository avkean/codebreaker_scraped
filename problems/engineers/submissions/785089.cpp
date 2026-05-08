#include "engineers.h"
#include <bits/stdc++.h>
#define ll long long
#define pii pair<int,int>
using namespace std;

const int MAX=200005;
const int INF=1<<30;

vector<int> adj[MAX];
vector<pii> adj2[MAX];
pii A[MAX];

set<pii> se;

int c=0;
int L[MAX],R[MAX];
void dfs(int x,int p){
	L[x]=c++;
	for (auto y:adj[x]){
		if (y==p) continue;
		dfs(y,x);
	}
	R[x]=c-1;
}

bool inline calc(set<pii>::iterator a,set<pii>::iterator b){
	if (b==se.end()) return 1;
	return L[(*b).second]>R[(*a).second];
}
void ins(int x,int i,int &v){
	se.insert({x,i});
	auto it=se.lower_bound({x,-1});
	auto itl=prev(it);
	auto itr=next(it);
	if (it!=se.begin()) v-=calc(itl,itr), v+=calc(itl,it);
	v+=calc(it,itr);
}
void rem(int x,int i,int &v){
	auto it=se.lower_bound({x,-1});
	auto itl=prev(it);
	auto itr=next(it);
	if (it!=se.begin()) v+=calc(itl,itr), v-=calc(itl,it);
	v-=calc(it,itr);
	se.erase({x,i});
}

int solve(int N, int D, std::vector<int> C, std::vector<int> P, std::vector<int> Q) {
    for (int i=0;i<N-1;i++) adj[P[i]].push_back(Q[i]),adj[Q[i]].push_back(P[i]);
    for (int i=0;i<N;i++) A[i]={C[i],i};
    sort(A,A+N);
    
    if (A[N-1].first-A[0].first<=D) return 0;
    
    dfs(0,-1);
    for (int i=0;i<N;i++){
		for (auto x:adj[i]) adj2[i].push_back({L[x],x});
		sort(adj2[i].begin(),adj2[i].end());
		if (i!=0) adj2[i].erase(adj2[i].begin());
	}
    
    int r=0;
    int ans=INF;
	int v=0;
	for (int i=0;i<N;i++) ins(L[i],i,v);
	int c=0;
	if (se.size()>=2){
		auto x=*se.begin(),y=*(++se.begin()),z=*(--se.end());
		auto t=*(--upper_bound(adj2[x.second].begin(),adj2[x.second].end(),y));
		c=L[z.second]<=R[t.second];
	}
	for (int l=0;l<N;l++){
		while (r<N&&A[r].first-A[l].first<=D) rem(L[A[r].second],A[r].second,v),r++;
		int c=0;
		if (se.size()>=2){
			auto x=*se.begin(),y=*(++se.begin()),z=*(--se.end());
			auto t=*(--upper_bound(adj2[x.second].begin(),adj2[x.second].end(),y));
			c=(!calc(se.begin(),++se.begin()))&&L[z.second]<=R[t.second];
		}
		ans=min(ans,v+c);
		ins(L[A[l].second],A[l].second,v);
	}
	return (ans+1)/2;
}
