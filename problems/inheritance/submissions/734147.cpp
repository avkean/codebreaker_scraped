#include <bits/stdc++.h>
#define int long long
#define pii pair<int,int>
using namespace std;

struct dsu {
    vector<int> par;
    vector<int> rnk;
    
    void init(int v) {
    	par.resize(v);
    	rnk.resize(v);
    	for (int i=0;i<v;i++) par[i]=i;
    	for (int i=0;i<v;i++) rnk[i]=1;
    }
    
    int root(int v) {
    	if (par[v]==v) return v;
    	else return par[v] = root(par[v]);
    }
    
    void merge(int u, int v) {
    	int pu = root(u);
    	int pv = root(v);
    	if (rnk[pu]>=rnk[pv]) {
    		par[pv]=pu;
    		if (rnk[pu]==rnk[pv]) rnk[pu]++;
    	}
    	else par[pu]=pv;
    }
    
    bool sameSet(int u, int v) {
    	return root(u) == root(v);
    }
};

signed main() {
	ios_base::sync_with_stdio(0);
	cin.tie(NULL);
	
	int n,m,k;cin>>n>>m>>k;
	set<pair<pii,pii>, greater<pair<pii,pii>>> edges; // (weight, index, start, end}
	for (int i=0;i<m;i++) {
		int a,b,c;cin>>a>>b>>c; a--; b--;
		edges.insert({{c,i},{a,b}});
	}
	//sort(edges.begin(),edges.end(),greater<pair<pii,pii>>());
	
	int ans[m]; memset(ans, 0, sizeof(ans));
	
	dsu trees[k];
	for (int i=0;i<k;i++) trees[i].init(n);
	for (pair<pii,pii> edge: edges) {
	    int l=0,r=k-1;
	    int result=INT_MAX;
		while (l<=r) {
		    int mid=(l+r)/2;
    		if (trees[mid].sameSet(edge.second.first,edge.second.second)) {
    		    l=mid+1;
    		}
    		else {
    		    r=mid-1;
    		    result=min(result,mid);
    		}
		}
		if (result>=k) continue;
		trees[result].merge(edge.second.first,edge.second.second);
    			ans[edge.first.second]=result+1;
	}
	//for (pair<pii,pii> edge: mst) edges.erase(edge);
	//if (edges.empty()) break;
	for (int x: ans) cout<<x<<"\n";
	return 0;
}