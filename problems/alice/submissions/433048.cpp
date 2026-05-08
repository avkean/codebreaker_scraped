#include <bits/stdc++.h>
using namespace std;
#include "alice.h"
int alice(int n){
	int cur=0,par[n];
	int q=0;
	memset(par,-1,sizeof(par));
	for(int i=1; i<n; i++){
		int x=ask(cur,i);
		q++;
		if(x==1){
			par[cur]=i;
			cur=i;
		}
		else par[i]=cur;
	}
	int root=cur;
	bool alive[n];
	for(int i=0; i<n; i++) alive[i]=1;
	int rout=0;
	for(int i=0; i<n; i++){
		if(i==root||par[i]==root) continue;
		int x=ask(root,i);
		q++;
		if(x==1){
			par[root]=i;
			rout++;
			if(rout>1){
				alive[root]=0;
				break;
			}
		}
		else alive[i]=0;
	}
	if(alive[root]){
		return root;
	}
	bool no_triangles=true;
	assert(no_triangles); //check that there are no triangles
	vector<int> yay;
	for(int i=0; i<n; i++) if(alive[i]) yay.push_back(i);
	while(yay.size()>2){
		int a=yay.back();
		yay.pop_back();
		int b=yay.back();
		yay.pop_back();
		int c=yay.back();
		yay.pop_back();
		if(par[a]!=b&&par[b]!=a){
			int x=ask(a,b);
			if(x==1) alive[a]=0,yay.push_back(b);
			else alive[b]=0,yay.push_back(a);
			yay.push_back(c);
		}
		else if(par[b]!=c&&par[c]!=b){
			int x=ask(c,b);
			if(x==1) alive[c]=0,yay.push_back(b);
			else alive[b]=0,yay.push_back(c);
			yay.push_back(a);
		}
		else{
			assert(par[a]!=c&&par[c]!=a);
			int x=ask(c,a);
			if(x==1) alive[c]=0,yay.push_back(a);
			else alive[a]=0,yay.push_back(c);
			yay.push_back(b);
		}
		q++;
	}
	assert(yay.size()==2);
	int a=yay[0],b=yay[1];
	int num=0;
	for(int i=0; i<n; i++){
		if(i==a) continue;
		if(ask(a,i)==1) num++;
		q++;
	}
	assert(q<4*n);
	if(num<=1) return a;
	num=0;
	for(int i=0; i<n; i++){
		if(i==b) continue;
		if(ask(b,i)==1) num++;
		q++;
	}
	assert(q<4*n);
	if(num<=1) return b;
	return -1;
}