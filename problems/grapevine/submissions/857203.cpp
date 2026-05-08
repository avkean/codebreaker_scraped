#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define f first
#define s second

const int maxn=100005, maxq=100005, inf=1e15;
struct node{
	int s, e, m, v, lz;
	node *l, *r;
	node(int S, int E){
		s=S, e=E, m=(s+e)/2, v=inf, lz=0;
		if(s!=e){
			l=new node(s, m);
			r=new node(m+1, e);
		}
	}
	void prop(){
		if(lz==0 or s==e) return;
		l->v += lz, r->v += lz, l->lz += lz, r->lz += lz;
		lz=0;
	}
	int combine(int a, int b){
		return min(a, b);
	}
	void upd(int S, int E, int DV){
		if(S<=s and e<=E){
			v += DV;
			lz += DV;
			return;
		}
		prop();
		if(E <= m) l->upd(S, E, DV);
		else if(S > m)r->upd(S, E, DV);
		else l->upd(S, m, DV), r->upd(m+1, E, DV);
		v=combine(l->v, r->v);
	}
	int qry(int S){
		if(s==e){
			return v;
		}
		prop();
		if(S <= m) return l->qry(S);
		else return r->qry(S);
	}
} *root[maxn];
int n, q;
vector<vector<pair<int,int>>> al(maxn);
vector<int> lay(maxn, inf), ss(maxn), st(maxn, 0), oridep(maxn, 0), len(maxn, 0), cpar(maxn);
vector<vector<int>> in(maxn), out(maxn);

int t=0;
void subtree_size(int x, int p, int layer){
	ss[x]=1;
	for(auto [it, w] : al[x]){
		if(it==p or lay[it] <= layer)continue;
		subtree_size(it, x, layer);
		ss[x] += ss[it];
	}
}
int find_centroid(int x, int p, int layer, int full){
	for(auto [it, w] : al[x]){
		if(it==p or lay[it] <= layer)continue;
		if(ss[it] > full/2) return find_centroid(it, x, layer, full);
	}
	return x;
}
void dfs(int x, int p, int head, int cd){
	root[head]->upd(t, t, cd);
	in[x].push_back(t++);
	for(auto [it, w] : al[x]){
		if(it == p or lay[it] <= lay[head])continue;
		if(lay[head] == 0){
			len[it]=w;
			oridep[it]=oridep[x]+1;
		}
		dfs(it, x, head, cd + w);
	}
	out[x].push_back(t-1);
}

int build(int x, int par, int layer){
	subtree_size(x, -1, layer);
	int cent=find_centroid(x, -1, layer, ss[x]);
	lay[cent]=layer;
	t=0;
	root[cent]=new node(0, ss[x]-1);
	dfs(cent, -1, cent, 0);
	//printf("centroid %lld subtree size %lld", cent, ss[x]);
	//cout<<endl;
	//printf("centroid %lld, min %lld\n", cent, root[cent]->v);
	cpar[cent]=par;
	//printf("centroid %lld layer %lld, parent %lld\n", cent, layer, par);
	for(auto [it, w] : al[cent]){
		if(lay[it] == inf) build(it, cent, layer+1);
	}
	return cent;
}

signed main(){
	ios_base::sync_with_stdio(false);
	cin.tie(0);
	cin>>n>>q;
	for (int i=1;i<=n-1;i++){
		int a,b,c;cin>>a>>b>>c;
		al[a].push_back({b,c});
		al[b].push_back({a, c});
	}
	build(1, -1, 0);
	/*for(int i=1;i<=n;i++){
		cout<<len[i]<<" "<<oridep[i]<<"\n";
	}
	cout<<endl;*/
	/*for(int i=1;i<=n;i++){
		printf("node i %lld : \n", i);
		for(auto j : in[i]){
			cout<<j <<" ";
		}
		cout<<endl;
		for(auto j : out[i]){
			cout<<j <<" ";
		}
		for(int j=0;j<(int)in[i].size();j++){
			printf(" (%lld, %lld) ", in[i][j], out[i][j]);
		}
		cout<<endl;
	}*/
	for(int qind=0;qind<q;qind++){
		int ins, x, y, w;
		cin>>ins>>x;
		if(ins==1){//seek
			int alr=0, cn=x, ans=inf;
			while(cn != -1){
				ans=min(ans, alr + root[cn]->v);
				if (cpar[cn] != -1){
					alr = root[cpar[cn]]->qry(in[x][lay[cn]-1]);
					if (alr >= inf) alr -= inf;
				}
				cn = cpar[cn];
			}
			if(ans >= inf)cout<<-1<<'\n';
			else cout<<ans<<'\n';
		}
		else if(ins == 2){ // soak
			int dv=inf;
			if(st[x] == 0) dv=-inf;
			st[x] = !st[x];
			int cn=x;
			while(cn != -1){
				//assert(in[cn].count(x));
				root[cn]->upd(in[x][lay[cn]], in[x][lay[cn]], dv);
				//printf("updating centroid %lld, now min is %lld\n", cn, root[cn]->v);
				cn = cpar[cn];
			}
		}
		else if(ins == 3){ // anneal
			cin >> y >> w;
			assert(lay[x] != lay[y]);
			assert(oridep[x] != oridep[y]);
			int cn=(lay[x] < lay[y] ? x : y);
			int lower=(oridep[x] < oridep[y] ? y : x);
			int dv=w-len[lower];
			//printf("dv is %lld\n", dv);
			len[lower]=w;
			while(cn != -1){
				//assert(in[cn].count(x));
				//assert(in[cn].count(y));
				if(in[x][lay[cn]] < in[y][lay[cn]]){ // x is higher than y, upd y subtree
					root[cn]->upd(in[y][lay[cn]], out[y][lay[cn]], dv);
				}
				else {//update x subtree;
					root[cn]->upd(in[x][lay[cn]], out[x][lay[cn]], dv);
				}
				cn = cpar[cn];
			}
		}
	}
}
