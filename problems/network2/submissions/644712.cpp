/*
_____________________.
|____________________|   $$\                                                            $$\           $$\        $$\               
|____________________|   $$ |                                                           \__|          $$ |       $$ |              
|____________________| $$$$$$\    $$$$$$\  $$$$$$\  $$$$$$$\   $$$$$$$\        $$$$$$\  $$\  $$$$$$\  $$$$$$$\ $$$$$$\    $$$$$$$\ 
|____________________| \_$$  _|  $$  __$$\ \____$$\ $$  __$$\ $$  _____|      $$  __$$\ $$ |$$  __$$\ $$  __$$\\_$$  _|  $$  _____|
|____________________|   $$ |    $$ |  \__|$$$$$$$ |$$ |  $$ |\$$$$$$\        $$ |  \__|$$ |$$ /  $$ |$$ |  $$ | $$ |    \$$$$$$\  
                         $$ |$$\ $$ |     $$  __$$ |$$ |  $$ | \____$$\       $$ |      $$ |$$ |  $$ |$$ |  $$ | $$ |$$\  \____$$\ 
                         \$$$$  |$$ |     \$$$$$$$ |$$ |  $$ |$$$$$$$  |      $$ |      $$ |\$$$$$$$ |$$ |  $$ | \$$$$  |$$$$$$$  |
            へ   ♡        \____/ \__|      \_______|\__|  \__|\_______/       \__|      \__| \____$$ |\__|  \__|  \____/ \_______/ 
         ૮ - ՛)                                                                             $$\   $$ |    
         / ⁻ ៸|                                                                              \$$$$$$  |   are human rights :3
     乀 (ˍ,ل ل                       													     \______/ 

*/

#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace __gnu_pbds;

template <typename T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
template <typename T>
using ordered_multiset = tree<pair<T, long long>, null_type, less<pair<T, long long>>, rb_tree_tag, tree_order_statistics_node_update>;

#define ll long long
#define ld long double
#define inf (ll)1e18
#define pb push_back
#define se second
#define fi first
#define endl '\n'
#define mp make_pair
#define pll pair<ll,ll>
#define kth_smallest find_by_order
#define num_of_smaller order_of_key
#define DEBUG // comment before sub

#ifdef DEBUG
#define show(x) cerr<<#x<<" is "<<x<<endl;
#define show2(x,y) cerr<<#x<<" is "<<x<<" "<<#y<<" is "<<y<<endl;
#define show3(x,y,z) cerr<<#x<<" is "<<x<<" "<<#y<<" is "<<y<<" "<<#z<<" is "<<z<<endl;
#define show4(x,y,z,a) cerr<<#x<<" is "<<x<<" "<<#y<<" is "<<y<<" "<<#z<<" is "<<z<<" "<<#a<<" is "<<a<<endl;
#define show_vec(a) for(auto &i:a)cerr<<i<<" ";cerr<<endl;
#define skillissue cerr<<"your code is running\n";
#define getchar_unlocked _getchar_nolock // comment before submission
#else
#define show(x)
#define show2(x,y)
#define show3(x,y,z)
#define show4(x,y,z,a)
#define show_vec(a)
#define skillissue
#endif

#define fori(x) for(ll i=0;i<x;i++)
#define forj(y) for(ll j=0;j<y;j++)

/*

inline int readint() {
    int x=0; char ch=getchar_unlocked(); bool s=1;
    while(ch<'0'||ch>'9'){if(ch=='-')s=0;ch=getchar_unlocked();}
    while(ch>='0'&&ch<='9'){x=(x<<3)+(x<<1)+ch-'0';ch=getchar_unlocked();}
    return s?x:-x;
}

*/

const ll maxn=8e4+1;
ll leaves[maxn];
vector<ll> adj[maxn];
ll depth[maxn], pre[maxn], end1[maxn];
ll par[maxn], sz[maxn], hp[maxn], counter=0;
ll n;
struct node {
		ll S, E;
		ordered_set<pll> val; 
		node *l, *r;
		node (ll s, ll e) {
				S = s;
				E = e;
				for(ll i=s;i<=e;i++){
					val.insert(mp(leaves[i],i));
				}
				if (S==E) return;
				ll M = (S+E)/2;
				l = new node(S, M);
				r = new node(M+1, E);
		}
		void up(ll p, ll v) {
				val.erase(mp(leaves[p],p));
				val.insert(mp(v,p));
				if(S==E) {
						leaves[p]=v;
						return;
				}
				int M = (S+E)/2;
				if (p <= M) l->up(p,v);
				else r->up(p,v);
		}
		ll qry(ll x,ll y,ll aaaa) {
				if (E < x or S > y) return 0; // *
				if (x<=S and E<=y) return val.size()-val.num_of_smaller(mp(aaaa,inf));
				return (l->qry(x, y,aaaa)+ r->qry(x,y,aaaa)); // *
		}
};
node *root=new node(0,maxn);

void dfs(ll cur,ll p){
	par[cur]=p; // optional
	sz[cur]=1;
	if(adj[cur].size()>=2&&adj[cur][0]==p){
		swap(adj[cur][0],adj[cur][1]);
	}
	for(ll &i:adj[cur]){
		if(i==p)continue;
		dfs(i,cur);
		sz[cur]+=sz[i];
		if(sz[i]>sz[adj[cur][0]])swap(i,adj[cur][0]);
	}
}

void nt(ll x,ll h,ll d) { // x = node, p = parent
		hp[x]=h;
		depth[x]=d;
    pre[x] = counter++; 
    for (int i : adj[x]) {
        if (i == par[x]) continue; 
        if (i == adj[x][0]) nt(i,h,d+1);
        else nt(i,i,d+1);
    }
    end1[x] = counter-1;
} 

ll qry2(ll a,ll b,ll v){
		ll ans=0;
		while(hp[a] != hp[b]) {
		    if(depth[hp[a]] > depth[hp[b]]) swap(a,b);
		    ans+=root->qry(pre[hp[b]], pre[b],v);
		    b = par[hp[b]];
		}
		if(depth[a] > depth[b])
		    swap(a,b);
		ans+=root->qry(pre[a], pre[b],v);
		return ans;
}

ll qry(ll a,ll b,ll v){
	ll lo=-1,hi=(ll)1e8+5;
	while(lo<hi-1){
		ll x=(lo+hi)/2;
		if(qry2(a,b,x)<v){
			hi=x;
		}else{
			lo=x;
		}
	}
	return hi;
}

int main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	ll q;cin>>n>>q;
	ll arr[n];
	fori(n){
		cin>>arr[i];
	}
	fori(n-1){
		ll a,b;cin>>a>>b;a--;b--;
		adj[a].pb(b);
		adj[b].pb(a);
	}
	dfs(0,0);
	nt(0,0,0);
	fori(n){
		root->up(pre[i],arr[i]);
	}
	while(q--){
		ll t,a,b;cin>>t>>a>>b;
		if(t==0){
			a--;
			root->up(pre[a],b);
		}else{
			a--;b--;
			ll ans=qry(a,b,t);
			if(ans==0){
				cout<<"invalid request!"<<endl;
			}else{
				cout<<ans<<endl;
			}
		}
	}
}
