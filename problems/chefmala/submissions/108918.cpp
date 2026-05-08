//雪花飄飄北風嘯嘯
//天地一片蒼茫

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#include <ext/rope>
using namespace std;
using namespace __gnu_pbds;
using namespace __gnu_cxx;
#define int long long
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

struct node{
	int s,e,m;
	int val=0,lazy=0;
	node *l,*r;
	
	node (int _s,int _e){
		s=_s,e=_e,m=s+e>>1;
		
		if (s!=e){
			l=new node(s,m);
			r=new node(m+1,e);
		}
	}
	
	void propo(){
		if (lazy){
			val+=lazy;
			if (s!=e){
				l->lazy+=lazy;
				r->lazy+=lazy;
			}
			lazy=0;
		}
	}
	
	void update(int i,int j,int k){
		if (s==i && e==j) lazy+=k;
		else{
			if (j<=m) l->update(i,j,k);
			else if (m<i) r->update(i,j,k);
			else l->update(i,m,k),r->update(m+1,j,k);
			
			l->propo(),r->propo();
			val=min(l->val,r->val);
		}
	}
	
	int query(int i,int j){
		propo();
		if (s==i && e==j) return val;
		else if (j<=m) return l->query(i,j);
		else if (m<i) return r->query(i,j);
		else return min(l->query(i,m),r->query(m+1,j));
	}
} *root;

int n;
vector<tuple<int,int,int,int> > v;

int arr[200005];
int brr[200005];
int crr[200005];
int drr[200005];

vector<ii> stkc;
vector<ii> stkd;

bool alive[200005];

signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin.exceptions(ios::badbit | ios::failbit);
	
	int TC;
	cin>>TC;
	while (TC--){
		cin>>n;
		v.clear();
		root=new node(0,n);
		stkc.clear();
		stkd.clear();
		
		int A,B,C,D;
		rep(x,0,n){
			cin>>A>>B>>C>>D;
			v.pub({A,B,C,D});
		}
		
		sort(all(v));
		
		rep(x,0,n) tie(arr[x],brr[x],crr[x],drr[x])=v[x];
		
		//corner case: pick 1 only
		vector<int> a(arr,arr+n),b(brr,brr+n);
		sort(all(a)); reverse(all(a));
		sort(all(b)); reverse(all(b));
		
		int ans=1e18;
		rep(x,0,n) ans=min(ans,a[arr[x]==a[0]]+b[brr[x]==b[0]]+crr[x]+drr[x]);
		
		stkc.pub({0,n});
		stkd.pub({0,n});
		root->update(n,n,arr[n-1]);
		
		int currc=0,currd=0;
		
		rep(x,n,0){
			currc=max(currc,crr[x]);
			currd=max(currd,drr[x]);
			stkc.pub({currc,x});
			stkd.pub({currd,x});
			
			root->update(x,x,(x?arr[x-1]:0)+currc+currd);
		}
		
		reverse(all(stkc));
		reverse(all(stkd));
		
		vector<int> idx;
		rep(x,0,n) idx.pub(x);
		sort(all(idx),[](int i,int j){
			return brr[i]<brr[j];
		});
		
		ans=min(ans,root->query(1,n-1)+brr[idx[n-1]]);
		
		rep(x,0,n) alive[x]=true;
		int pos=0;
		
		rep(x,n,1){
			alive[idx[x]]=false;
			int c=crr[idx[x]],d=drr[idx[x]];
			
			while (stkc.back().fi<c){
				auto temp=stkc.back(); stkc.pob();
				root->update(stkc.back().se+1,temp.se,c-temp.fi);
			}
			if (stkc.back().se!=n) stkc.pub({c,n});
			
			while (stkd.back().fi<d){
				auto temp=stkd.back(); stkd.pob();
				root->update(stkd.back().se+1,temp.se,d-temp.fi);
			}
			if (stkd.back().se!=n) stkd.pub({d,n});
			
			while (!alive[pos]) pos++;
			ans=min(ans,root->query(pos+1,n)+brr[idx[x-1]]);
		}
		
		cout<<ans<<endl;
	}
}
