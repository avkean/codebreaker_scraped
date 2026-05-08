//雪花飄飄北風嘯嘯
//天地一片蒼茫

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#include <ext/rope>
using namespace std;
using namespace __gnu_pbds;
using namespace __gnu_cxx;
#define ll long long
#define ii pair<ll,ll>
#define iii pair<ii,ll>
#define fi first
#define se second
#define endl '\n'
#define debug(x) cout << #x << " is " << x << endl;

#define rep(x,start,end) for(auto x=(start)-((start)>(end));x!=(end)-((start)>(end));((start)<(end)?x++:x--))
#define all(x) (x).begin(),(x).end()
#define sz(x) (int)(x).size()

ll MAX(ll a){return a;}
ll MIN(ll a){return a;}
template<typename... Args>
ll MAX(ll a,Args... args){return max(a,MAX(args...));}
template<typename... Args>
ll MIN(ll a,Args... args){return min(a,MIN(args...));}

#define indexed_set tree<ll,null_type,less<ll>,rb_tree_tag,tree_order_statistics_node_update>

mt19937 rng(chrono::system_clock::now().time_since_epoch().count());

struct UFDS{
	int p[100005];
	int s[100005];
	vector<ii> op;
	
	UFDS(){
		rep(x,0,100005){
			p[x]=x;
			s[x]=1;
		}
	}
	
	int parent(int i){
		if (i==p[i]) return i;
		else return parent(p[i]);
	}
	
	void unions(int i,int j){
		i=parent(i),j=parent(j);
		
		if (i==j) return;
		if (s[i]>s[j]) swap(i,j);
		
		p[i]=j;
		s[j]+=s[i];
		op.push_back(ii(i,j));
	}
	
	void roll(int ss){
		while (sz(op)>ss){
			p[op.back().fi]=op.back().fi;
			s[op.back().se]-=s[op.back().fi];
			
			op.pop_back();
		}
	}
} ufds=UFDS();


struct Q{
	int u,v;
	int id;
	
	Q(int a,int b,int c){
		u=a,v=b,id=c;
	}
};

int n,q;
vector<Q> qq[100005];
map<ii,ii> last;
int ans[100005];

struct E{
	int u,v;
	int pow;
	
	E(int a,int b,int c){
		u=a,v=b,pow=c;
	}
};

struct node{
	int s,e,m;
	vector<E> edges;
	node *l,*r;
	
	node (int _s,int _e){
		s=_s,e=_e,m=s+e>>1;
		
		if (s!=e){
			l=new node(s,m);
			r=new node(m+1,e);
		}
	}
	
	void update(int i,int j,E val){
		if (s==i && e==j) edges.push_back(val);
		else if (j<=m) l->update(i,j,val);
		else if (m<i) r->update(i,j,val);
		else l->update(i,m,val),r->update(m+1,j,val);
	}
	
	void dfs(int pow){
		int stk_sz=sz(ufds.op);
		
		for (auto &it:edges){
			if (it.pow<=pow){
				ufds.unions(it.u,it.v);
			}
		}
		
		if (s!=e){
			l->dfs(pow);
			r->dfs(pow);
		}
		else{
			for (auto &it:qq[s]){
				if (ufds.parent(it.u)==ufds.parent(it.v)){
					ans[it.id]=pow;
				}
			}
		}
		
		ufds.roll(stk_sz);
	}
} *root=new node(0,100003);

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	
	memset(ans,-1,sizeof(ans));
	
	cin>>n>>q;
	
	int a,b,c;
	
	int oper_idx=0;
	int query_idx=0;
	
	rep(x,0,q){
		cin>>a;
		
		if (a==0){
			cin>>a>>b>>c;
			if (a>b) swap(a,b);
			
			last[ii(a,b)]=ii(++oper_idx,c);
		}
		else if (a==1){
			cin>>a>>b;
			if (a>b) swap(a,b);
			
			root->update(last[ii(a,b)].fi,oper_idx,E(a,b,last[ii(a,b)].se));
			//cout<<last[ii(a,b)].fi<<" "<<oper_idx<<" "<<a<<" "<<b<<endl;
			oper_idx++;
			
			last.erase(ii(a,b));
		}
		else{
			cin>>a>>b;
			
			qq[oper_idx].push_back(Q(a,b,query_idx++));
		}
	}
	
	for (auto &it:last){
		root->update(it.se.fi,100003,E(it.fi.fi,it.fi.se,it.se.se));
		//cout<<it.se.fi<<" "<<100005<<" "<<it.fi.fi<<" "<<it.fi.se<<endl;
	}
	
	rep(x,10,0) root->dfs(x);
	
	rep(x,0,query_idx) cout<<ans[x]<<endl;
}