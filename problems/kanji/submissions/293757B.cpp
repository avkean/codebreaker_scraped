#include "Bruno.h"
#include <bits/stdc++.h>
using namespace std;

#define pf printf
#define pb push_back
#define sz(x) ((int)x.size())
#define all(x) x.begin(),x.end()
#define LINF 4023456789123456789ll
typedef long long ll;
typedef pair<int,int> ii;
typedef pair<ll,int> li;
typedef tuple<ll,int,int> lii;

#define maxn 305
#define maxm 90005

int pv[maxn][maxn];

void backtrack(int s,int t,vector<int> &ans,int A[]){
	if(s==t)return;
	ans.pb(pv[s][t]);
	if(A[pv[s][t]]==t)assert(false);
	backtrack(s,A[pv[s][t]],ans,A);
}

void Bruno(int N,int M,int A[],int B[],ll C[],int Q,int S[],int T[],int K,int U[],int L,int X[]){
	int idk[maxm];
	for(int i=0;i<M;++i)idk[i]=0;
	for(int i=0;i<K;++i){
		idk[U[i]]=1;
	}
	vector<lii> AL[maxn];
	for(int i=0;i<M;++i){
		if(idk[i])continue;
		AL[A[i]].pb({C[i],B[i],i});
	}
	ll dist[maxn][maxn];
	for(int i=0;i<N;++i){
		for(int j=0;j<N;++j)dist[i][j]=LINF;
		priority_queue<li,vector<li>,greater<li>> pq;
		dist[i][i]=0;
		pq.push({0,i});
		while(!pq.empty()){
			auto[d,u]=pq.top();
			pq.pop();
			if(d!=dist[i][u])continue;
			for(auto[w,v,id]:AL[u]){
				if(dist[i][v]>dist[i][u]+w){
					dist[i][v]=dist[i][u]+w;
					pv[i][v]=id;
					pq.push({dist[i][v],v});
				}
			}
		}
	}
	auto getd=[&](int x,int y,int i,int r=0){
		if(i==K)return dist[x][y];
		else return min(LINF,dist[x][A[U[i]]]+dist[B[U[i]]][y]+r*C[U[i]]);
	};
	auto cmp=[&](int l,int r,int i,int j){
		ll dli=getd(S[l],T[l],i),dlj=getd(S[l],T[l],j);
		ll dri=getd(S[r],T[r],i),drj=getd(S[r],T[r],j);
		return dli-dlj<dri-drj;
	};
	int mn[maxn];
	for(int i=0;i<Q;++i)mn[i]=0;
	unsigned long long res=0;
	for(int i=L-1;i>=0;--i){
		res<<=1;
		res+=X[i];
	}
	for(int i=1;i<=K;++i){
		for(int j=0;j<i;++j){
			vector<int> v;
			for(int x=0;x<Q;++x){
				if(mn[x]==j)v.pb(x);
			}
			sort(all(v),[&](int l,int r){return cmp(l,r,i,j);});
			//up to some point i is better
			int sent=res%(sz(v)+1);
			res/=sz(v)+1;
			for(int x=0;x<sent;++x){
				mn[v[x]]=i;
			}
		}
	}
	for(int i=0;i<Q;++i){
		vector<int> ans;
		if(mn[i]==K)backtrack(S[i],T[i],ans,A);
		else{
			backtrack(B[U[mn[i]]],T[i],ans,A);
			ans.pb(U[mn[i]]);
			backtrack(S[i],A[U[mn[i]]],ans,A);
		}
		while(!ans.empty()){
			Answer(ans.back());
			ans.pop_back();
		}
		Answer(-1);
	}
}
