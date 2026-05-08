#include <bits/stdc++.h>
#define int long long
using namespace std;
typedef pair<int,int> pii;


int n; vector<pii> adj[500004];
int depth[500004], p[500004][25];
int dist[500004];

void dfs(int x) {
    for (pii edge: adj[x]) {
		int n = edge.first;
        if (n==p[x][0]) continue;
        depth[n]=depth[x]+1;
        dist[n]=dist[x]+edge.second;
        p[n][0]=x;
        dfs(n);
    }
}

int kpar(int x, int k) {
    for (int i=24;i>=0;i--) {
		if(x==-1)break;
        if(k&(1LL<<i)) x=p[x][i];
    }
    return x;
}

int lca(int x, int y) {
    if (depth[x]<depth[y]) swap(x,y);
    x=kpar(x,depth[x]-depth[y]); 
    if (x==y) return x;
    for (int k=24;k>=0;k--) {
        if (p[x][k]!=p[y][k]) {
            x=p[x][k];
            y=p[y][k];
        }
    }
    return p[x][0];
}

void init() {
	for (int k=1;k<25;k++) {
        for (int i=1;i<n;i++) {
            p[i][k]=p[p[i][k-1]][k-1];
        }
    }
}

signed main() {
	cin>>n;
	for(int i=0;i<n-1;i++) {
		int a,b,w; cin>>a>>b>>w;
		adj[a].push_back({b,w});
		adj[b].push_back({a,w});
	}
	
	depth[0]=0, dist[0]=0;
	dfs(0);
	init();
	
	int q; cin>>q;
	for(int i=0;i<q;i++) {
		int a,b,c,d,e; cin>>a>>b>>c>>d>>e;
		int root = lca(lca(lca(a,b),lca(c,d)),e);
		int ab = lca(a,b), ac = lca(a,c), ad = lca(a,d), ae = lca(a,e), 
			bc = lca(b,c), bd = lca(b,d), be = lca(b,e), cd = lca(c,d), 
			ce = lca(c,e), de = lca(d,e);
		int abc = lca(lca(a,b),c), abd = lca(lca(a,b),d), abe = lca(lca(a,b),e), 
		acd = lca(lca(a,c),d), ace = lca(lca(a,c),e), ade = lca(lca(a,d),e), bcd = lca(lca(b,c),d), 
		bce = lca(lca(b,c),e), bde = lca(lca(b,d),e), cde = lca(lca(c,d),e);
		int bcde = lca(lca(b,c),lca(d,e)), acde=lca(lca(a,c),lca(d,e)),
		abde = lca(lca(a,b),lca(d,e)), abce=lca(lca(a,b),lca(c,e)), abcd =lca(lca(a,b),lca(c,d));
		
		int ans = dist[a]-dist[root] + dist[b]-dist[root] + dist[c]-dist[root] + dist[d]-dist[root] + dist[e]-dist[root]
				- (dist[ab]-dist[root]) - (dist[ac]-dist[root]) - (dist[ad]-dist[root]) - (dist[ae]-dist[root]) - (dist[bc]-dist[root])
				- (dist[bd]-dist[root]) - (dist[be]-dist[root]) - (dist[cd]-dist[root]) - (dist[ce]-dist[root]) - (dist[de]-dist[root])
				+ dist[abc]-dist[root] + dist[abd]-dist[root] + dist[abe]-dist[root] + dist[acd]-dist[root] + dist[ace]-dist[root]
				+ dist[ade]-dist[root] + dist[bcd]-dist[root] + dist[bce]-dist[root] + dist[bde]-dist[root] + dist[cde]-dist[root]
				- (dist[bcde]-dist[root]) - (dist[acde]-dist[root]) - (dist[abde]-dist[root]) - (dist[abce]-dist[root]) - (dist[abcd]-dist[root]);
		cout<<ans<<"\n";
	}
}
