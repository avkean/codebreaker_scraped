#include "Anna.h"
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

#define maxn 305
#define maxm 90005

void Anna(int N,int M,int A[],int B[],ll C[],int Q,int S[],int T[],int K,int U[]){
	int idk[maxm];
	for(int i=0;i<M;++i)idk[i]=0;
	for(int i=0;i<K;++i){
		idk[U[i]]=1;
	}
	vector<li> AL[maxn];
	for(int i=0;i<M;++i){
		if(idk[i])continue;
		AL[A[i]].pb({C[i],B[i]});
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
			for(auto[w,v]:AL[u]){
				if(dist[i][v]>dist[i][u]+w){
					dist[i][v]=dist[i][u]+w;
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
	unsigned long long prod=1,res=0;
	for(int i=1;i<=K;++i){
		for(int j=0;j<i;++j){
			vector<int> v;
			for(int x=0;x<Q;++x){
				if(mn[x]==j)v.pb(x);
			}
			sort(all(v),[&](int l,int r){return cmp(l,r,i,j);});
			//up to some point i is better
			int send=sz(v);
			for(int x=0;x<sz(v);++x){
				if(getd(S[v[x]],T[v[x]],i,1)>=getd(S[v[x]],T[v[x]],j,1)){//j is now better
					send=x;
					break;
				}
				else mn[v[x]]=i;//i is better
			}
			res+=prod*send;
			prod*=sz(v)+1;
		}
	}
	for(int i=0;i<64;++i){
		Tap((res>>i)&1);
	}
}
