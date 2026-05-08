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
#define i4 tuple<int,int,int,int>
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

int n,m,k;
map<ii,int> M;
i4 q[100005];

vector<ii> v;
int last[100005];
int pp[100005];

vector<ii> edges;

const int B=1024;
bitset<B> bs[400005];

int cnt[50005];
bool die[50005];

signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin.exceptions(ios::badbit | ios::failbit);
	
	cin>>k>>n>>m;
	
	int a,b,c,d;
	rep(x,0,m){
		cin>>a>>b>>c>>d;
		c--,d--;
		
		q[x]={a,b,c,d};
		
		if (a==0){
			v.pub({c+n,b}); v.pub({d+n,b+1});
			v.pub({d,b+1}); v.pub({c,b});
		}
		else{
			v.pub({c,b}); v.pub({c+n,b});
			v.pub({d,b}); v.pub({d+n,b});
		}
	}
	
	memset(last,-1,sizeof(last));
	memset(pp,-1,sizeof(pp));
	
	sort(all(v),[](ii i,ii j){
		if (i.fi/n!=j.fi/n) return i<j;
		else if (i.fi/n==0) return i.se>j.se;
		else return i.se<j.se;
	});
	v.erase(unique(all(v)),v.end());
	
	rep(x,0,sz(v)){
		tie(a,b)=v[x];
		
		if (pp[a]!=-1) edges.pub({pp[a],x});
		pp[a]=x;
		
		if (a>=n) last[a]=x;
		else if (last[a]==-1) last[a]=x;
		M[{a,b}]=x;
	}
	
	
	rep(x,0,m){
		tie(a,b,c,d)=q[x];
		
		if (a==0){
			edges.pub({M[{c+n,b}],M[{d+n,b+1}]});
			edges.pub({M[{d,b+1}],M[{c,b}]});
		}
		else{
			edges.pub({M[{c,b}],M[{d+n,b}]});
			edges.pub({M[{d,b}],M[{c+n,b}]});
		}
	}
	
	sort(all(edges)); reverse(all(edges));
	
	// rep(x,0,2*n) cout<<last[x]<<" "; cout<<endl;
	// for (auto [a,b]:edges) cout<<a<<"_"<<b<<" "; cout<<endl;
	
	for (int x=0;x<n;x+=B){
		rep(y,0,400005) bs[y].reset();
		rep(y,x,min(x+B,n)) if (last[n+y]!=-1) bs[last[n+y]][y-x]=1;
		
		for (auto [a,b]:edges) bs[a]|=bs[b];
		
		bitset<B> mask;
		
		rep(y,x,min(x+B,n)) if (last[y]!=-1 && bs[last[y]][y-x]) die[y]=true,mask[y-x]=1;
		rep(y,0,n){
			if (last[y]!=-1) cnt[y]+=(mask|bs[last[y]]).count();
			else cnt[y]+=mask.count();
		}
	}
	
	rep(x,0,n){
		if (die[x]) cout<<0<<endl;
		else cout<<n-1-cnt[x]<<endl;
	}
}
