#include <bits/stdc++.h>
#include "hunter.h"
using namespace std;

vector<int>adjlist[5000];
vector<int>fi,se;
int n,m;

void dfs(int x,int p){
	if(m<=x&&x<n+m)fi.push_back(x);
	else if(m<=x)se.push_back(x);
	for(int i:adjlist[x]){
		if(i==p)continue;
		dfs(i,x);
	}
}

void hunter(int N, int M, int S, int D, std::vector<int> A, std::vector<int> B){
	n=N;m=M;
	for(int i=0;i<m+2*n-1;i++){
		adjlist[A[i]].push_back(B[i]);
		adjlist[B[i]].push_back(A[i]);
	}
	dfs(0,-1);
	for(int i=0;i<n;i++)search_towns(fi[i],se[i]);
}