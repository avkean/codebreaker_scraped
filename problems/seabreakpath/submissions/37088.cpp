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
#define debug(x) cout << #x << ": " << x << endl

#define pub push_back
#define pob pop_back
#define puf push_front
#define pof pop_front
#define lb lower_bound
#define ub upper_bound

#define rep(x,start,end) for(auto x=(start)-((start)>(end));x!=(end)-((start)>(end));((start)<(end)?x++:x--))
#define all(x) (x).begin(),(x).end()
#define sz(x) (int)(x).size()

#define indexed_set tree<ll,null_type,less<ll>,rb_tree_tag,tree_order_statistics_node_update>
//change less to less_equal for non distinct pbds, but erase will bug

mt19937 rng(chrono::system_clock::now().time_since_epoch().count());

const ll INF=1e18;


ll n,k;
ll arr[500005];
ll col[500005];
ll nxt[500005];
ll occ[500005];

ll nval[500005];
ll ncol[500005];

struct node{
	int s,e,m;
	ll lazyadd=0,lazysq=0;
	ll val,col;
	ll flip=INF;
	//we flip anytime someone overtakes
	node *l,*r;
	
	node (int _s,int _e){
		s=_s,e=_e,m=s+e>>1;
		
		if (s!=e){
			l=new node(s,m);
			r=new node(m+1,e);
			
			merge();
		}
		else{
			val=nval[s]+k*ncol[s]*ncol[s];
			col=ncol[s];
		}
	}
	
	void propo(){
		if (lazyadd){
			val+=lazyadd;
			
			if (s!=e){
				l->lazyadd+=lazyadd;
				r->lazyadd+=lazyadd;
			}
			lazyadd=0;
		}
		if (lazysq){
			flip-=lazysq;
			assert(flip>=0);
			val-=k*(col*col-(col-lazysq)*(col-lazysq));
			col-=lazysq;
			
			if (s!=e){
				l->lazysq+=lazysq;
				r->lazysq+=lazysq;
			}
			lazysq=0;
		}
	}
	
	void merge(){
		if (l->val>=r->val){
			val=l->val;
			col=l->col;
		}
		else{
			val=r->val;
			col=r->col;
		}
		flip=min(l->flip,r->flip);
		if (l->val<r->val && l->col!=r->col) flip=min(flip,(r->val-l->val)/(r->col-l->col)/(2*k));
	}
	
	void update_add(int i,int j,ll k){
		propo();
		
		if (s==i && e==j){
			lazyadd+=k;
		}
		else{
			if (j<=m) l->update_add(i,j,k);
			else if (m<i) r->update_add(i,j,k);
			else l->update_add(i,m,k),r->update_add(m+1,j,k);
			
			l->propo(),r->propo();
			merge();
		}
	}
	
	void update_line(int i,int j,ll k){
		propo();
		
		if (s==i && e==j && flip>=k){
			lazysq+=k;
		}
		else{
			if (j<=m) l->update_line(i,j,k);
			else if (m<i) r->update_line(i,j,k);
			else l->update_line(i,m,k),r->update_line(m+1,j,k);
			
			l->propo(),r->propo();
			merge();
		}
	}
	
	ll query(int i){
		propo();
		
		if (s==e) return val;
		if (i<=m) return l->query(i);
		else return r->query(i);
	}
} *root;

int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin.exceptions(ios::badbit | ios::failbit);
	
	cin>>n>>k;
	rep(x,0,n) cin>>col[x]>>arr[x];
	
	rep(x,0,500005) occ[x]=INF;
	rep(x,n,0){
		nxt[x]=occ[col[x]];
		occ[col[x]]=x;
	}
	
	unordered_set<int> s;
	ll pref=0;
	rep(x,0,n){
		s.insert(col[x]);
		pref+=arr[x];
		
		nval[x]=pref;
		ncol[x]=sz(s);
	}
	
	root=new node(0,n-1);
	
	ll ans=root->val;
	
	rep(x,0,n-1){
		root->update_add(x,x,-INF);
		root->update_add(x+1,n-1,-arr[x]);
		if (x+1!=nxt[x]){
			root->update_line(x+1,min(nxt[x]-1,n-1),1);
		}
		
		ans=max(ans,root->val);
	}
	
	cout<<ans<<endl;
}
