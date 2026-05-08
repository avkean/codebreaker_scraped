#include <bits/stdc++.h>
using namespace std;

int n,m;
vector<int> adjl[200005];
int A[200005];
int B[200005];

int dep[200005];
int low[200005];
int p[200005][20];
int vis[200005];

vector<int> comps[200005];
int cnt = 0;
int i2,i1;

vector<int> stk;

void dfs(int node){
	vis[node] = 1;
	stk.push_back(node);
	low[node] = dep[node];
	for (auto x : adjl[node]){
		if ((node==i1 && x==i2)||(node==i2 && x==i1)) continue;
		if (x==p[node][0]) continue;
		if (vis[x]){
			low[node] = min(low[node],dep[x]);
		}
		else{
			dep[x] = dep[node]+1;
			p[x][0] = node;
			dfs(x);
			low[node] = min(low[node],low[x]);
			if (low[x]>=dep[node]){
				int num = cnt++;
				while (stk.back()!=node){
					comps[num].push_back(stk.back());
					stk.pop_back();
				}
				comps[num].push_back(node);
			}
		}
	}
}

int v1[200005];
int v2[200005];

int lca(int a, int b){
	if (dep[a]<dep[b]) swap(a,b);
	int t = dep[a]-dep[b];
	for (int x = 0; x<20; x++){
		if (t&(1<<x)) a = p[a][x];
	}
	if (a==b) return a;
	for (int x = 19; x>=0; x--){
		if (p[a][x]!=p[b][x]){
			a = p[a][x];
			b = p[b][x];
		}
	}
	return p[a][0];
}

void dfs2(int node){
	vis[node] = 1;
	v2[node] = v1[node];
	for (auto x : adjl[node]){
		if ((node==i1 && x==i2)||(node==i2 && x==i1)) continue;
		if (vis[x]) continue;
		dfs2(x);
		v2[node] += v2[x];
	}
}

int ign;


void dfs3(int node){
	vis[node] = 1;
	low[node] = dep[node];
	for (auto x : adjl[node]){
		if (x==p[node][0]) continue;
		if (vis[x]){
			low[node] = min(low[node],dep[x]);
		}
		else{
			dep[x] = dep[node]+1;
			p[x][0] = node;
			dfs3(x);
			low[node] = min(low[node],low[x]);
		}
	}
}

int e1[200005];
int e2[200005];

int main(){
	scanf("%d%d",&n,&m);
	for (int x = 0; x<m; x++){
		int a,b;
		scanf("%d%d",&a,&b);
		adjl[a].push_back(b);
		adjl[b].push_back(a);
		e1[x] = a;
		e2[x] = b;
	}
	int k;
	scanf("%d",&k);
	for (int x = 0; x<k; x++){
		scanf("%d%d",&A[x],&B[x]);
	}
	p[1][0] = 0;
	dfs(1);
	for (int y = 1; y<20; y++){
		for (int x = 1; x<=n; x++){
			p[x][y] = p[p[x][y-1]][y-1];
		}
	}
	for (int x = 0; x<k; x++){
		v1[A[x]]++;
		v1[B[x]]++;
		v1[lca(A[x],B[x])]-=2;
	}
	for (int x = 1; x<=n; x++) vis[x] = 0;
	int b1 = 0;
	int b2 = 0;
	dfs2(1);
	for (int x = 2; x<=n; x++){
		if (low[x]<dep[x]) continue;
		//printf("%d bridge\n",x);
		if (v2[x]>=b1){
			b2 = b1;
			b1 = v2[x];
		}
		else if (v2[x]>=b2){
			b2 = v2[x];
		}
	}
	int ans1 = b1+b2;
	int ans2 = 0;
	
	if (n<=2000 && m<=2000 && k<=2000){
		for (int k1 = 0; k1<m; k1++){
			i1 = e1[k1];
			i2 = e2[k1];
			for (int x = 1; x<=n; x++){
				vis[x] = 0;
				v2[x] = 0;
				v1[x] = 0;
				dep[x] = 0;
				p[x][0] = 0;
			}
			cnt = 0;
			dfs(1);
			bool br = false;
			for (int x = 2; x<=n; x++){
				if (!vis[x]) {
					br = true;
					break;
				}
			}
			if (br) continue;
			for (int y = 1; y<20; y++){
				for (int x = 1; x<=n; x++){
					p[x][y] = p[p[x][y-1]][y-1];
				}
			}
			for (int x = 0; x<k; x++){
				v1[A[x]]++;
				v1[B[x]]++;
				v1[lca(A[x],B[x])]-=2;
			}
			for (int x = 1; x<=n; x++) vis[x] = 0;
			dfs2(1);
			for (int x = 2; x<=n; x++){
				if (low[x]<dep[x]) continue;
				ans2 = max(ans2,v2[x]);
			}
		}
		printf("%d",max(ans1,ans2));
		return 0;
	}
	
	for (int x = 0; x<cnt; x++){
		if (comps[x].size()<=2) continue;
		
	}
	
	printf("%d",max(ans1,ans2));
}
