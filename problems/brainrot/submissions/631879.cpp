// how much centroid decomp will we be doing in ioi trng
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
vector<int> adj[121010];

int centP[121010], sub[121010];
int dfs1(int x, int p) {
  sub[x]=1;
  for(auto i: adj[x]) if(i!=p&¢P[i]==-2) sub[x]+=dfs1(i,x);
  return sub[x];
}
int dfs2(int x, int p, int n) {
  for(auto i: adj[x]) if(i!=p&¢P[i]==-2&&sub[i]>(n/2)) return dfs2(i,x,n);
  return x;
}
void dfs3(int x, int p) {
  int cent = dfs2(x,-1,dfs1(x,-1));
  centP[cent]=p;
  for(auto i: adj[cent]) if(centP[i]==-2) dfs3(i,cent);
}

int pa[121010], j[121010], h[121010];
void dfs4(int x, int p) {
  pa[x]=p;
  for(auto i: adj[x]) if(i!=p) {
    h[i]=h[x]+1;
    j[i]=(h[j[j[x]]]+h[x]==(h[j[x]]<<1)?j[j[x]]:x);
    dfs4(i,x);
  }
}
int lca(int x, int y) {
  if(h[x]>h[y]) swap(x,y);
  while(h[y]>h[x]) y=(h[j[y]]<h[x]?pa[y]:j[y]);
  while(x!=y) {
    if(j[x]==j[y]) x=pa[x],y=pa[y];
    else x=j[x],y=j[y];
  }
  return x;
}
int distance(int x, int y) {return h[x]+h[y]-2*h[lca(x,y)];}
// please end my depression and suffering

vector<pair<int,int>> diAdj[4000000];
ll dist[4000000];
// btw this func name is what i get when i type dijkstra quickly cuz jk=esc
void dtra(int s) {
  dist[s]=0;
  priority_queue<pair<ll,int>,vector<pair<ll,int>>,greater<pair<ll,int>>> pq;
  for(pq.push({0,s});pq.size();) {
    auto [d, x] = pq.top(); pq.pop();
    if(d!=dist[x]) continue;
    for(auto [i,di]: diAdj[x]) if(d+di<dist[i]) {
      dist[i]=d+di;
      pq.push({dist[i],i});
    }
  }
}

vector<long long> find_spread(int N, int M, vector<int> A, vector<int> B, vector<int> P, vector<int> D, vector<int> C) {
  for(int i=0;i<N-1;i++) adj[A[i]].push_back(B[i]),adj[B[i]].push_back(A[i]);
  fill(centP,centP+N,-2);
  dfs3(0,-1); dfs4(0,-1);

  vector<int> in[N], out[N];
  vector<vector<int>> guys[N];
  for(int i=0;i<N;i++) for(int j=i;~j;j=centP[j]) {
    int d = distance(i,j);
    if(guys[j].size()<=d) guys[j].resize(d+1);
    guys[j][d].push_back(i);
  }

  int c = N+M;
  for(int i=0;i<N;i++) {
    in[i].resize(guys[i].size());
    out[i].resize(guys[i].size());
    iota(in[i].begin(),in[i].end(),c);
    iota(out[i].begin(),out[i].end(),c+guys[i].size());
    for(int j=0;j<int(guys[i].size())-1;j++)
      diAdj[in[i][j+1]].push_back({in[i][j],0}),
      diAdj[out[i][j]].push_back({out[i][j+1],0});
    for(int j=0;j<guys[i].size();j++) {
      for(auto k: guys[i][j]) diAdj[k].push_back({out[i][j],0});
      for(auto k: guys[i][j]) diAdj[in[i][j]].push_back({k,C[k]});
    }
    c += 2 * guys[i].size();
  }

  for(int i=0;i<M;i++) for(int j=P[i];~j;j=centP[j]) {
    int d = distance(P[i],j);
    if(D[i]<d) continue;
    diAdj[i+N].push_back({in[j][min(D[i]-d,int(guys[j].size())-1)],0});
    diAdj[out[j][min(D[i]-d,int(guys[j].size())-1)]].push_back({i+N,0});
  }

  fill(dist,dist+4000000,3e14);
  dtra(N);
  vector<long long> v(M); for(int i=0;i<M;i++) v[i]=(dist[i+N]>2e14?-1:dist[i+N]);
  return v;
}
int main() {
	int n, m; cin >> n >> m;
	vector<int> a(n-1), b(n-1), p(m), d(m), c(n);
	for(int i=0;i<n-1;i++) cin>>a[i]>>b[i];
	for(int i=0;i<m;i++) cin>>p[i]>>d[i];
	for(int i=0;i<n;i++) cin>>c[i];
	vector<long long> ans = find_spread(n,m,a,b,p,d,c);
	for(int i=0;i<m;i++) cout<<ans[i]<<" ";
}