#include <bits/stdc++.h>
using namespace std;

#define int long long
#define ii pair<int,int>
#define iii tuple<int,int,int>
#define fi first
#define se second
#define endl '\n'

#define puf push_front
#define pub push_back
#define pof pop_front
#define pob pop_back
#define lb lower_bound
#define ub upper_bound

#define rep(x,s,e) for (int x=(s)-((s)>(e));x!=(e)-((s)>(e));((s)<(e))?x++:x--)
#define all(x) (x).begin(),(x).end()
#define sz(x) (int) (x).size()

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

const int INF=1e18;

struct line{
	int m,c;
	
	int eval(int x){
		return m*x+c;
	}
};

struct node{
	int s,e,m;
	line val={0,INF};
	node *l,*r;
	
	node (int _s,int _e){
		s=_s,e=_e,m=s+e>>1;
		
		if (s!=e){
			l=new node(s,m);
			r=new node(m+1,e);
		}
	}
	
	void update(line i){
		bool lo=val.eval(s)>i.eval(s);
		bool mi=val.eval(m)>i.eval(m);
		bool hi=val.eval(e)>i.eval(e);
		
		if (mi) swap(val,i);
		if (lo==hi || i.c==INF || s==e) return;
		
		if (lo!=mi) l->update(i);
		else r->update(i);
	}
	
	int query(int i){
		if (val.c==INF) return INF;
		if (s==e) return val.eval(i);
		if (i<=m) return min(l->query(i),val.eval(i));
		else return min(r->query(i),val.eval(i));
	}
	
	void clear(){
		if (val.c==INF) return;
		val={0,INF};
		if (s!=e){
			l->clear();
			r->clear();
		}
	}
} *root=new node(0,100005);

int n,k;
vector<ii> al[100005];

ii pp[100005];
ii val[100005];
ii memo[200005];

ii dfs(int i,int p,int id){ //(values,size)
	if (memo[id]!=ii(-1,-1)) return memo[id];
	
	if (pp[i]==ii(-1,-1)){
		val[i]={1,1};
		for (auto [it,id]:al[i]){
			if (it==p){
				pp[i]={it,id};
				continue;
			}
			auto temp=dfs(it,i,id);
			val[i].fi+=temp.fi+temp.se;
			val[i].se+=temp.se;
		}
		
		return memo[id]=val[i];
	}
	else{
		auto temp1=dfs(p,i,id^1);
		auto temp2=dfs(pp[i].fi,i,pp[i].se);
		
		ii res={
			val[i].fi+temp2.fi-temp1.fi+temp2.se-temp1.se,
			val[i].se+temp2.se-temp1.se
		};
		
		return memo[id]=res;
	}
}

int cost[100005];
int cost2[200005];

bool used[100005];
int ss[100005];

void dfs_ss(int i,int p){
	ss[i]=1;
	for (auto [it,id]:al[i]){
		if (it==p || used[it]) continue;
		dfs_ss(it,i);
		ss[i]+=ss[it];
	}
}

struct dat{
	int u,v;
	int id;
	int depth;
};

vector<dat> lines;
void dfs2(int i,int p,int id,int d){
	lines.pub({p,i,id,d});
	for (auto [it,id]:al[i]){
		if (it==p || used[it]) continue;
		dfs2(it,i,id,d+1);
	}
}

void centroid(int i){
	dfs_ss(i,-1);
	
	int curr=i,currp=-1;
	
	while (true){
		bool done=true;
		for (auto [it,id]:al[curr]){
			if (it==currp || used[it]) continue;
			if (ss[it]>=(ss[i]+1)/2){
				currp=curr;
				curr=it;
				done=false;
				break;
			}
		}
		if (done) break;
	}
	
	//cout<<curr<<" "<<ss[i]<<endl;
	
	//process shit here
	rep(zzz,0,2){
		root->clear();
		root->update({-0,cost[curr]});
		
		for (auto [it,id]:al[curr]) if (!used[it]){
			lines.clear();
			dfs2(it,curr,id,0);
			
			int temp1=dfs(curr,it,id^1).se;
			for (auto [u,v,id2,depth]:lines){
				//update the main edge
				cost2[id]=min(cost2[id],cost[v]-temp1*depth);
				
				//update itself
				int temp2=dfs(v,u,id2).se;
				cost2[id2^1]=min(cost2[id2^1],
					root->query(temp2)-depth*temp2
				);
			}
			
			for (auto [u,v,id2,depth]:lines){
				//add to segtree
				root->update({-(depth+1),cost[v]});
			}
		}
		reverse(all(al[curr]));
	}
	
	
	used[curr]=true;
	
	for (auto [it,id]:al[curr]) if (!used[it]) centroid(it);
}

int dfs3(int i,int p,int id,int d){ //ans[x]=dfs3(x,-1,0)
	int res=cost2[id]-dfs(i,p,id).se*d;
	//if (res==-11) cout<<i<<" "<<p<<" "<<d<<endl;
	
	for (auto [it,id]:al[i]){
		if (it==p) continue;
		res=min(res,dfs3(it,i,id,d+1));
	}
	return res;
}

int ans[100005];

void centroid2(int i){
	dfs_ss(i,-1);
	
	int curr=i,currp=-1;
	
	while (true){
		bool done=true;
		for (auto [it,id]:al[curr]){
			if (it==currp || used[it]) continue;
			if (ss[it]>=(ss[i]+1)/2){
				currp=curr;
				curr=it;
				done=false;
				break;
			}
		}
		if (done) break;
	}
	
	//cout<<curr<<" "<<ss[i]<<endl;
	
	//process shit here
	rep(zzz,0,2){
		root->clear();
		
		for (auto [it,id]:al[curr]) if (!used[it]){
			lines.clear();
			dfs2(it,curr,id,0);
			
			int temp1=dfs(curr,it,id^1).se;
			for (auto [u,v,id2,depth]:lines){
				//solve the centroid
				ans[curr]=min(ans[curr],cost2[id2]-dfs(v,u,id2).se*depth);
				
				//update itself
				ans[v]=min(ans[v],root->query(depth+1));
				
				//solve the childs (the main edge will dissapear)
				//cout<<curr<<" "<<v<<" "<<it<<" "<<depth<<endl;
				ans[v]=min(ans[v],cost2[id^1]-dfs(curr,it,id^1).se*depth);
			}
			
			for (auto [u,v,id2,depth]:lines){
				//add to segtree
				root->update({-dfs(v,u,id2).se,cost2[id2]-dfs(v,u,id2).se*depth});
			}
		}
		reverse(all(al[curr]));
	}
	
	
	used[curr]=true;
	
	for (auto [it,id]:al[curr]) if (!used[it]) centroid2(it);
}

signed main(){
	cin.tie(0);
	cout.tie(0);
	cin.sync_with_stdio(false);
	
	int TC;
	cin>>TC;
	while (TC--){
		cin>>n>>k;
		rep(x,1,n+1) al[x].clear();
		rep(x,1,n+1) pp[x]=ii(-1,-1);
		rep(x,0,2*n) memo[x]=ii(-1,-1);
		rep(x,1,n+1) used[x]=false;
		
		int a,b;
		rep(x,0,n-1){
			cin>>a>>b;
			al[a].pub({b,2*x});
			al[b].pub({a,2*x+1});
		}
		
		rep(x,1,n+1){
			cost[x]=0;
			for (auto [it,id]:al[x]) cost[x]+=dfs(it,x,id).fi;
		}
		
		rep(x,0,2*(n-1)) cost2[x]=1e18;
		centroid(1);
		
		rep(x,1,n+1){
			for (auto [y,id]:al[x]){
				cost2[id]+=-dfs(x,y,id^1).fi-dfs(y,x,id).fi;
			}
		}
		
		if (k==1){
			int ans=1e18;
			rep(x,1,n+1){
				for (auto [y,id]:al[x]){
					ans=min(ans,cost2[id]+cost2[id^1]+dfs(x,y,id^1).fi+dfs(y,x,id).fi);
				}
			}
			cout<<ans<<endl;
		}
		else if (k==2){
			int ans=1e18;
			for (auto [it,id]:al[1]) ans=min(ans,dfs3(it,1,id,0));
			cout<<cost[1]+ans<<endl;
		}
		else{
			rep(x,1,n+1) used[x]=false;
			
			//rep(x,1,n+1) ans[x]=1e18;
			//rep(i,1,n+1){
				//ans[i]=1e18;
				//for (auto [it,id]:al[i]) ans[i]=min(ans[i],dfs3(it,i,id,0));
			//}
			//rep(x,1,n+1) cout<<ans[x]<<" "; cout<<endl;
			
			rep(x,1,n+1) ans[x]=1e18;
			centroid2(1);
			//rep(x,1,n+1) cout<<ans[x]<<" "; cout<<endl;
			
			rep(x,1,n+1) cout<<ans[x]+cost[x]<<" "; cout<<endl;
		}
	}
}
