#include <bits/stdc++.h>
using namespace std;

#define int long long
#define ii pair<int,int>
#define fi first
#define se second

#define puf push_front
#define pof pop_front
#define pub push_back
#define pob pop_back
#define lb lower_bound
#define ub upper_bound

#define rep(x,s,e) for (int x=(s)-((s)>(e));x!=(e)-((s)>(e));((s)<(e))?x++:x--)
#define all(x) (x).begin(),(x).end()
#define sz(x) (int) (x).size()

mt19937 rng(chrono::system_clock::now().time_since_epoch().count());

const int INF=5e18;

struct line{
	int m,c;
	
	int eval(int x){
		return m*x+c;
	}
};

struct node{
	int s,e,m;
	line val={0,INF};
	node *l=nullptr,*r=nullptr;
	
	node (int _s,int _e){
		s=_s,e=_e,m=s+e>>1;
	}
	
	void update(line i){
		bool lo=val.eval(s)>i.eval(s);
		bool mi=val.eval(m)>i.eval(m);
		bool hi=val.eval(e)>i.eval(e);
		
		if (mi) swap(val,i);
		
		if (i.c==INF || lo==hi) return;
		if (lo!=mi){
			if (s==m) return;
			if (l==nullptr) l=new node(s,m-1);
			l->update(i);
		}
		if (hi!=mi){
			if (m==e) return;
			if (r==nullptr) r=new node(m+1,e);
			r->update(i);
		}
	}
	
	int query(int x){
		int res=val.eval(x);
		
		if (l!=nullptr && x<=m-1) res=min(res,l->query(x));
		if (r!=nullptr && m+1<=x) res=min(res,r->query(x));
		return res;
	}
};

struct node2{
	int s,e,m;
	node *val=new node(0,1000005);
	node2 *l,*r;
	
	node2 (int _s,int _e){
		s=_s,e=_e,m=s+e>>1;
		
		if (s!=e){
			l=new node2(s,m);
			r=new node2(m+1,e);
		}
	}
	
	void update(int i,line k){
		val->update(k);
		if (s==e) return;
		if (i<=m) l->update(i,k);
		else r->update(i,k);
	}
	
	int query(int i,int j,int x){
		if (s==i && e==j) return val->query(x);
		else if (j<=m) return l->query(i,j,x);
		else if (m<i) return r->query(i,j,x);
		else return min(l->query(i,m,x),r->query(m+1,j,x));
	}
} *root[200005];

int n,T;
ii arr[200005];
int len[200005];
vector<ii> al[200005];

int ss[200005];
int d[200005];
int pp[200005];
int hp[200005];
int in[200005];
int cnt[200005];

int w[200005];

void dfs_ss(int i){
	ss[i]=1;
	
	for (auto &it:al[i]){
		dfs_ss(it.fi);
		ss[i]+=ss[it.fi];
		if (ss[al[i][0].fi]<ss[it.fi]) swap(al[i][0],it);
	}
}

vector<int> stk;
vector<int> preorder;
void dfs_hld(int i){
	preorder.pub(i);
	
	if (i!=1){
		int lo=-1,hi=sz(stk)-1,mi;
		while (hi-lo>1){
			mi=hi+lo>>1;
			
			if (d[i]-d[stk[mi]]<=len[i]) hi=mi;
			else lo=mi;
		}
		len[i]=stk[hi];
	}
	stk.pub(i);
	for (auto [it,D]:al[i]){
		d[it]=d[i]+D;
		pp[it]=i;
		if (it==al[i][0].fi){
			hp[it]=hp[i];
			in[it]=in[i]+1;
			cnt[hp[i]]++;
		}
		else{
			hp[it]=it;
		}
		dfs_hld(it);
	}
	stk.pob();
}

vector<ii> proc[200005]; //the highest guy we query to in heavy chain, idx

signed main(){
	cin.tie(0);
	cout.tie(0);
	cin.sync_with_stdio(false);
	
	cin>>n>>T;
	
	int a,b;
	rep(x,2,n+1){
		cin>>a>>b>>arr[x].fi>>arr[x].se>>len[x];
		al[a].pub({x,b});
	}
	
	dfs_ss(1);
	in[1]=0,pp[1]=-1,hp[1]=1;
	dfs_hld(1);
	
	
	//rep(x,1,n+1) cout<<pp[x]<<" "; cout<<endl;
	//rep(x,1,n+1) cout<<hp[x]<<" "; cout<<endl;
	rep(x,1,n+1) if (hp[x]==x) root[x]=new node2(0,cnt[x]);
	
	rep(x,2,n+1){
		int curr=pp[x];
		
		while (hp[curr]!=hp[len[x]]){
			proc[curr].pub({0,x});
			curr=pp[hp[curr]];
		}
		proc[curr].pub({in[len[x]],x});
	}
	
	rep(x,2,n+1) w[x]=INF;
	for (auto x:preorder){
		w[x]+=arr[x].fi*d[x]+arr[x].se;
		root[hp[x]]->update(in[x],{-d[x],w[x]});
		for (auto [a,b]:proc[x]){
			w[b]=min(w[b],root[hp[x]]->query(a,cnt[hp[x]],arr[b].fi));
		}
	}
	
	rep(x,2,n+1) cout<<w[x]<<endl;
}
