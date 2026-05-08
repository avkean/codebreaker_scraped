#include "supertrees.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <iostream>
#include <iomanip>
#include <limits.h>
#include <set>
#include <string>
#include <queue>
#include <stack>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <deque>
#include <map>
#include <chrono>
#include <random>
#include <bitset>
#include <tuple>
#define SZ(x) int(x.size())
#define FR(i,a,b) for(int i=(a);i<(b);++i)
#define FOR(i,n) FR(i,0,n)
#define FAST ios::sync_with_stdio(0); cin.tie(0); cout.tie(0)
#define A first
#define B second
#define mp(a,b) make_pair(a,b)
typedef long long LL;
typedef long double LD;
typedef unsigned long long ULL;
typedef unsigned __int128 U128;
typedef __int128 I128;
typedef std::pair<int,int> PII;
typedef std::pair<LL,LL> PLL;
using namespace std;

//if it is in a cycle, all its values are 2
//we will never have >1 cycle in a component, otherwise >=4 ways to move
//bunch of paths leading into a cycle?

const int MAXN=1002;
int p[MAXN];
vector<int> c[MAXN];
int id[MAXN];

int f(int x){
	if (p[x]==x) return x;
	return p[x]=f(p[x]);
}

void un(int a, int b){
	a=f(a); b=f(b);
	if (a==b) return;
	if (SZ(c[a])<SZ(c[b])) swap(a,b);
	FOR(i,SZ(c[b])) c[a].push_back(c[b][i]);
	p[b]=a;
}

void init(int n){
	FOR(i,n){
		p[i]=i;
		c[i].push_back(i);
	}
}

int construct(vector<vector<int> > g){
	int n=SZ(g);
	init(n);
	
	FOR(i,n){;
		FOR(j,n){
			if (g[i][j]==1) un(i,j);
			if (g[i][j]==3) return 0;
		}
	}
	
	vector<vector<int> > ans;
	ans.reserve(n);
	FOR(i,n){
		vector<int> tmp(n,0);
		ans.push_back(tmp);
	}
	
	vector<int> pars;
	FOR(i,n) if (p[i]==i) pars.push_back(i);
	int m=SZ(pars);
	
	vector<bool> used(m,false);
	int idx=0;
	FOR(i,m){
		if (used[i]) continue;

		vector<int> tmp;
		queue<int> q;
		q.push(i);
		used[i]=true;

		while(!q.empty()){
			int u=q.front();
			q.pop();
			tmp.push_back(pars[u]);

			FOR(v,m){
				if (!used[v] && g[pars[u]][pars[v]]==2){
					used[v]=true;
					q.push(v);
				}
			}
		}

		if (SZ(tmp)==2) return 0;
		if (SZ(tmp)==1){
			id[tmp[0]]=idx;
			idx++;
			continue;
		}
		
		tmp.push_back(tmp[0]);
		FOR(j,SZ(tmp)-1){
			if (tmp[j]==tmp[j+1]) continue;
			ans[tmp[j]][tmp[j+1]]=ans[tmp[j+1]][tmp[j]]=1;
			id[tmp[j]]=idx;
		}
		idx++;
	}
	
	FOR(i,m){
		int u=pars[i];
		for (int v:c[u]){
			if (v!=u) ans[u][v]=ans[v][u]=1;
			id[v]=id[u];
		}
	}
	
	FOR(i,n){
		int pi=f(i);
		FR(j,i+1,n){
			int pj=f(j);
			if (g[i][j]==0){
				if (id[i]==id[j]) return 0;
			}
			if (g[i][j]==1){
				if (pi!=pj) return 0;
			}
			if (g[i][j]==2){
				if (pi==pj || id[i]!=id[j]) return 0;
			}
		}
	}
	
	build(ans);
	return 1;
}