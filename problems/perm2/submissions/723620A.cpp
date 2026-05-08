#include <bits/stdc++.h>

using namespace std;

typedef long long ll;
typedef vector<int> vi;
typedef long double ld;
typedef pair<int,int> ii;

#define fi first
#define se second
#define pb push_back

namespace enc{
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

vector<int> encode_base(int b, vector<int> k, vector<vector<int>> a) {
    assert(k.size() == a.size());
    int n = k.size();
    ld bits = 0;
    for (int i = 0; i < n; i++) {
        bits += a[i].size() * (log(k[i]) / log(b));
    }
    int m = ceil(bits);
    vector<int> x(m);
    for (int p = 0; p < m; p++) {
        int rem = 0;
        for (int i = n - 1; i >= 0; i--) {
            int l = a[i].size();
            for (int j = l - 1; j >= 0; j--) {
                rem = rem * k[i] + a[i][j];
                a[i][j] = rem / b;
                rem %= b;
            }
        }
        x[p] = rem;
    }
    return x;
}

vector<vector<int>> decode_base(int b, vector<int> k, vector<int> l, vector<int> x) {
    assert(k.size() == l.size());
    int n = k.size(), m = x.size();
    vector<vector<int>> a(n);
    for (int i = 0; i < n; i++) {
        a[i].resize(l[i]);
        for (int j = 0; j < l[i]; j++) {
            int rem = 0;
            for (int p = m - 1; p >= 0; p--) {
                rem = rem * b + x[p];
                x[p] = rem / k[i];
                rem %= k[i];
            }
            a[i][j] = rem;
        }
    }
    return a;
}

vi genperm(int N) //generates a random permutation of length N
{
	vector<int> permutation(N);

    for (int i = 0; i < N; i++)
        permutation[i] = i;

    shuffle(permutation.begin(), permutation.end(), rng);
    
    return permutation;
}

vi convert_perm_to_base_b(vi v, int b)
{
	//first, convert it into (x_0,x_1,...,x_{n-1}) s.t. 0<=x_i<=i
	int n=v.size();
	vi k(n);
	for(int i=0;i<n;i++) k[i]=i+1;
	vector<vi> a(n);
	for(int i=0;i<n;i++)
	{
		int c=0;
		for(int j=0;j<i;j++) c+=(v[j]<v[i]);
		a[i]={c};
	}
	return encode_base(b,k,a);
}

vi convert_perm_to_prufer(vi p, int v)
{
	int n=p.size();
	vi x = convert_perm_to_base_b(p,v);
	assert(int(x.size())<=v-2);
	while(x.size()<v-2) x.pb(0);
	return x;
}

vi convert_prufer_to_perm(vi x, int n, int v)
{
	vi k(n);
	for(int i=0;i<n;i++) k[i]=i+1;
	vi l(n,1);
	auto res = decode_base(v,k,l,x);
	vi invcount(n,0);
	for(int i=0;i<n;i++)
	{
		invcount[i]=res[i][0];
	}
	vi numbers(n);
	for(int i=0;i<n;i++) numbers[i]=i;
	vi ans(n);
	for(int i=n-1;i>=0;i--)
	{
		ans[i]=numbers[invcount[i]];
		numbers.erase(numbers.begin()+invcount[i]);
	}
	return ans;
}

const int N = 1000;
const int V = 875; //smallest V such that V^(V-2)>=N!
const int SQ = 30;
const int INF = int(1e9);

int compute_graph_cost(vector<ii> edges) //computes cost of a graph
{
	int m=edges.size();
	set<ii> S;
	int mx=0;
	for(auto e:edges) 
	{
		S.insert({min(e.fi,e.se),max(e.fi,e.se)});
		if(e.fi<0||e.se<0) return INF;
		mx=max(mx,max(e.fi,e.se));
		if(e.fi==e.se) return INF;
	}
	if(int(S.size())!=m) return INF;
	int n=mx+1;
	return n+m;
}

vector<ii> prufer_to_tree(vi prufer) 
{
	int n=prufer.size()+2;
	vector<ii> edges;
	vi deg(n,1);
	for(int i=0;i<n-2;i++) deg[prufer[i]]++;
	for(int i=0;i<n-2;i++)
	{
		int u = prufer[i];
		for(int j=0;j<n;j++)
		{
			if(deg[j]==1)
			{
				edges.pb({u,j});
				deg[u]--; deg[j]--;
				break;
			}
		}
	}
	vi deg1;
	for(int i=0;i<n;i++)
	{
		if(deg[i]>0)
		{
			assert(deg[i]==1); deg1.pb(i);
		}
	}
	assert(int(deg1.size())==2);
	edges.pb({deg1[0],deg1[1]});
	return edges;
}

vi tree_to_prufer(vector<ii> edges)
{
	int n=0;
	for(auto e:edges) n=max(n,max(e.fi,e.se)+1);
	vector<set<int> > adj(n);
	for(auto e:edges) {adj[e.fi].insert(e.se); adj[e.se].insert(e.fi);}
	vi prufer;
	for(int i=0;i<n-2;i++)
	{
		for(int j=0;j<n;j++)
		{
			if(adj[j].size()==1)
			{
				int v=(*adj[j].begin());
				adj[j].clear();
				adj[v].erase(j);
				prufer.pb(v);
				break;
			}
		}
	}
	assert(int(prufer.size())==n-2);
	return prufer;
}

vector<ii> tree_to_graph(vector<ii> edges) //constructs unlabeled graph from labeled tree
{
	int n=0;
	for(auto e:edges) n=max(n,max(e.fi,e.se)+1);
	vector<vi> adj(n); vi deg(n,0); int mxdeg=0;
	for(auto e:edges) {adj[e.fi].pb(e.se); adj[e.se].pb(e.fi); deg[e.fi]++; deg[e.se]++; mxdeg=max(mxdeg,max(deg[e.fi],deg[e.se]));}
	//cerr<<"MAX DEG OF TREE IS "<<mxdeg<<'\n';
	vector<ii> ans = edges;
	//add two chains
	for(int i=n;i+1<n+SQ;i++)
	{
		ans.pb({i,i+1});
	}
	for(int i=n+SQ;i+1<n+2*SQ;i++)
	{
		ans.pb({i,i+1});
	}
	ans.pb({n+1,n+2*SQ});
	ans.pb({n+SQ+1,n+2*SQ+1});
	for(int i=0;i<n;i++) 
	{
		int l=i/SQ; int r=i%SQ;
		ans.pb({i,n+l});
		ans.pb({i,n+r+SQ});
	}
	int rt1 = n+2*SQ+2;
	int rt2 = n+2*SQ+3;
	for(int i=n;i<n+SQ;i++) ans.pb({i,rt1});
	for(int i=n+SQ;i<n+2*SQ;i++) ans.pb({i,rt2});
	int cur=n+2*SQ+4;
	const int C=5;
	for(int i=0;i<C;i++) 
	{
		ans.pb({rt1,cur}); 
		ans.pb({rt2,cur});
		cur++;
	}
	ans.pb({rt1,cur++});
	return ans;
}

vector<ii> graph_to_tree(vector<ii> edges, int n)
{
	int maxn=0;
	for(auto e:edges) maxn=max(maxn,max(e.fi,e.se)+1);
	vector<set<int> > adj(maxn);
	vi deg(maxn,0);
	for(auto e:edges) {adj[e.fi].insert(e.se); adj[e.se].insert(e.fi); deg[e.fi]++; deg[e.se]++;}
	//find rt1 and rt2
	vector<ii> degs;
	for(int i=0;i<maxn;i++)
	{
		degs.pb({deg[i],i});
	}
	sort(degs.rbegin(),degs.rend());
	int rt1 = degs[0].se; int rt2 = degs[1].se;
	assert(degs[0].fi==degs[1].fi+1);
	vector<int> inchain(maxn,0);
	int mx=-int(1e9); int c1=0; int c2=0;
	int cnt1=0; int cnt2=0;
	for(int v:adj[rt1])
	{
		if(deg[v]>3) 
		{
			inchain[v]=1;
			cnt1++;
		}
		if(deg[v]>mx)
		{
			mx=deg[v]; c1=v;
		}
	}
	mx=-int(1e9);
	for(int v:adj[rt2])
	{
		if(deg[v]>3) 
		{
			inchain[v]=2;
			cnt2++;
		}
		if(deg[v]>mx)
		{
			mx=deg[v]; c2=v;
		}
	}
	for(int v:adj[c1])
	{
		if(inchain[v]==1&°[v]==SQ+2) {c1=v; break;}
	}
	for(int v:adj[c2])
	{
		if(inchain[v]==2&°[v]==SQ+2) {c2=v; break;}
	}
	//cerr<<c1<<' '<<c2<<' '<<deg[c1]<<' '<<deg[c2]<<'\n';
	//cerr<<"COUNTS: "<<cnt1<<' '<<cnt2<<'\n';
	vector<int> labelchain(maxn,-1);
	labelchain[c1]=0; labelchain[c2]=0;
	for(int i=1;i<=SQ-1;i++)
	{
		int nw=-1;
		for(int v:adj[c1])
		{
			if(inchain[v]!=1) continue;
			if(labelchain[v]!=-1) continue;
			nw=v;
		}
		//cerr<<i<<' '<<nw<<' '<<inchain[nw]<<'\n';
		assert(nw!=-1);
		labelchain[nw]=i; c1=nw;
	}
	for(int i=1;i<=SQ-1;i++)
	{
		int nw=-1;
		for(int v:adj[c2])
		{
			if(inchain[v]!=2) continue;
			if(labelchain[v]!=-1) continue;
			nw=v;
		}
		//cerr<<i<<' '<<nw<<' '<<inchain[nw]<<'\n';
		assert(nw!=-1);
		labelchain[nw]=i; c2=nw;
	}
	vector<ii> tree_edges;
	vector<int> labeltree(maxn,-1);
	for(int i=0;i<maxn;i++)
	{
		if(i==rt1||i==rt2) continue;
		if(inchain[i]!=0) continue;
		if(deg[i]==1) continue;
		bool isaux=false;
		for(int v:adj[i])
		{
			if(v==rt1||v==rt2){isaux=true; break;}
		}
		if(isaux) continue;
		//i is a node that is in the tree
		int l=-1; int r=-1;
		for(int v:adj[i])
		{
			if(inchain[v]==1) l=labelchain[v];
			if(inchain[v]==2) r=labelchain[v];
		}
		assert(l!=-1&&r!=-1);
		labeltree[i]=l*SQ+r;
	}
	for(int i=0;i<maxn;i++)
	{
		if(labeltree[i]==-1) continue;
		for(int v:adj[i])
		{
			if(labeltree[v]!=-1)
			{
				if(i<v) tree_edges.pb({labeltree[i],labeltree[v]});
			}
		}
	}
	assert(int(tree_edges.size())==n-1);
	return tree_edges;
}

int compute_cutoff(int n)
{
	ld target = 0;
	for(int i=2;i<=n;i++) target+=ld(log(i));
	int v=0;
	for(int i=7;;i++) //at least use n=7 to avoid edge cases
	{
		ld val = ld(i-2)*ld(log(i));
		if(val>=target) {v=i; break;}
	}
	return v;
}
}

vector<ii> encode(vi p)
{
	int n = p.size();
	vi test = p;
	sort(test.begin(),test.end());
	for(int i=0;i<n;i++) assert(test[i]==i);
	int v = enc::compute_cutoff(n);
	vi prufer = enc::convert_perm_to_prufer(p,v);
	vector<ii> T = enc::prufer_to_tree(prufer);
	vector<ii> G = enc::tree_to_graph(T);
	return G;
}