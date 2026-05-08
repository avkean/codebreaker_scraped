#include <bits/stdc++.h>
using namespace std;

int maxdepA[100005];
int maxdepB[100005];
vector<int> route;
int pA[100005];
int pB[100005];
vector<int> adjl[100005];
int goodnode[100005];
int goodA[100005];
int goodB[100005];
int A,B,D;

int dfs1(int node,int p){
	pA[node] = p;
	int ret = 0;
	if (node==B){
		ret = 1;
		route.push_back(node);
	}
	goodA[node] = goodnode[node];
	maxdepA[node] = 0;
	for (auto x : adjl[node]){
		if (x==p) continue;
		int res = dfs1(x,node);
		if (res){
			route.push_back(node);
			ret = 1;
		}
		maxdepA[node] = max(maxdepA[node],maxdepA[x]+1);
		goodA[node]+=goodA[x];
	}
	return ret;
}

void dfs2(int node, int p){
	pB[node] = p;
	maxdepB[node] = 0;
	goodB[node] = goodnode[node];
	for (auto x : adjl[node]){
		if (x==p) continue;
		dfs2(x,node);
		maxdepB[node] = max(maxdepB[node],maxdepB[x]+1);
		goodB[node] += goodB[x];
	}
	//printf("maxdepB %d = %d\n",node,maxdepB[node]);
}

void dfs3(int node, int p){
	goodnode[node] = 0;
	vector<int> vals;
	for (auto x : adjl[node]){
		vals.push_back(maxdepA[x]+1);
		if (maxdepA[x]+1>=D) goodnode[node]++;
	}
	goodnode[node] = goodnode[node]>=3;
	vector<int> pref;
	vector<int> suf;
	pref.resize(vals.size());
	suf.resize(vals.size());
	for (int x = 0; x<vals.size(); x++){
		if (x==0){
			pref[0] = vals[x];
		}
		else pref[x] = max(pref[x-1],vals[x]);
	}
	for (int x = ((int)vals.size())-1; x>=0; x--){
		if (x+1==vals.size()){
			suf[x] = vals[x];
		}
		else suf[x] = max(suf[x+1],vals[x]);
	}
	int origv = maxdepA[node];
	for (int x2 = 0; x2<vals.size(); x2++){
		int x = adjl[node][x2];
		if (x==p) continue;
		int t = 0;
		if (x2>0) t = max(t,pref[x2-1]);
		if (x2+1<adjl[node].size()) t = max(t,suf[x2+1]);
		maxdepA[node] = t;
		dfs3(x,node);
	}
	maxdepA[node] = origv;
}

int main(){
	int T;
	scanf("%d",&T);
	while (T--){
		int n;
		scanf("%d%d%d",&n,&A,&B);
		for (int x = 1; x<=n; x++) adjl[x].clear();
		for (int x = 0; x<n-1; x++){
			int a,b;
			scanf("%d%d",&a,&b);
			adjl[a].push_back(b);
			adjl[b].push_back(a);
		}
		route.clear();
		dfs1(A,0);
		D = route.size()-1;
		//printf("D = %d\n",D);
		dfs3(A,0);
		/*for (int x = 1; x<=n; x++){
			printf(goodnode[x]?"%d good %d\n":"%d bad %d\n",x,maxdepA[x]);
		}*/
		
		route.clear();
		dfs1(A,0);
		dfs2(B,0);
		
		int mxdA = maxdepB[A];
		int mxdB = maxdepA[B];
		if (goodA[B] || goodB[A]){
			printf("HAI\n");
			continue;
		}
		bool improved = true;
		bool found = false;
		while (improved){
			//printf("%d %d\n",mxdA,mxdB);
			improved = false;
			if (goodA[route[min(D,mxdA)]] || goodB[route[max(0,D-mxdB)]]){
				found = true;
				break;
			}
			int newA = maxdepB[route[max(0,D-mxdB)]]-min(mxdB,D);
			int newB = maxdepA[route[min(D,mxdA)]]-min(mxdA,D);
			if (newA!=mxdA || newB!=mxdB){
				improved = true;
			}
			mxdA = newA;
			mxdB = newB;
		}
		if (found){
			printf("HAI\n");
		}
		else{
			printf("IIE\n");
		}
		
	}
}
