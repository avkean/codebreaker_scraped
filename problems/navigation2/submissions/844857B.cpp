#include "Bruno.h"
#include <bits/stdc++.h>
using namespace std;

#define mp make_pair
#define pii pair<int, int>
#define fi first
#define se second
#define pb push_back

pii query(int y, int x, int a){
  return mp(y+1-(a-1)/3, x+1-(a-1)%3);
}

vector<int> Bruno(int k, vector<int> val){
	vector<int> ans(k);
	vector<pii> rel(9), rev(9);
	vector<vector<int> > grid(3, vector<int>(3)), graph(5, vector<int>(5, 0));
	int id=-1;
	for (int i=0; i<9; ++i){
		grid[i/3][i%3]=val[i];
		if (val[i]==12)id=i;
	}
	for (int i=0; i<9; ++i)rel[i]=mp(i/3-id/3, i%3-id%3);
	for (int i=0; i<9; ++i)graph[2+rel[i].fi][2+rel[i].se]=val[i];
	vector<int> vect;
	for (int i=0; i<3; ++i)for (int j=0; j<3; ++j)vect.pb(grid[(id/3+1+i)%3][(id%3+1+j)%3]);
	for (int i=0; i<5; ++i)for (int j=0; j<5; ++j)if (graph[i][j])rev[i%3*3+j%3]=mp(i, j);
	for (int i=0; i<k; ++i)if (vect[i]>=vect[7])++vect[i];
	for (int i=0; i<k; ++i)if (vect[i]>=9)++vect[i];
	int cy=3-id/3, cx=3-id%3;
	for (int i=0; i<k; ++i){
		if (vect[i]==10)ans[i]=0;
		else if (vect[i]==11)ans[i]=1;
		else if (vect[i]==12)ans[i]=2;
		else if (vect[i]==13)ans[i]=3;
		else{
			pii c=query(rev[i].fi, rev[i].se, vect[i]);
			if (cx<c.se)ans[i]=0;
			else if (cx>c.se)ans[i]=1;
			else if (cy<c.fi)ans[i]=2;
			else if (cy>c.fi)ans[i]=3;
			else ans[i]=4;
		}
	}
	return ans;
}