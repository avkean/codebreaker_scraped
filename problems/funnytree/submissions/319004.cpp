// where is my NOI first
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
using namespace chrono;
#pragma optimize("PLEASE_GIVE_ACCEPTED")
#define int long long
using ll = long long;
using ii = pair<int,int>;
#define fi first
#define se second
#define mp make_pair
#define pb emplace_back
#define pu emplace
#define pf emplace_front
#define sz(v) (int)(v.size())
#define REP(i,a,b) for(int i=a;i<b;i++)
#define RREP(i,a,b) for(int i=a-1;i>=b;i--)
#define all(v) v.begin(),v.end()
#define lb lower_bound
#define ub upper_bound
#define dieded(k) do {cout<<k; return 0;} while(0)
// Ordered set
// https://codeforces.com/blog/entry/11080
using namespace __gnu_pbds;
typedef tree<
int,
null_type,
less<int>,
rb_tree_tag,
tree_order_statistics_node_update>
ordered_set;
// Modular Arithmetic
template<int MOD> struct mint {
	explicit operator ll() const {return v;}
	mint(ll _v) {v=int32_t(_v%MOD); if(v<0) v+=MOD;}
	mint() {v=0;}
	mint& operator += (mint y) {v+=y.v; if(v>=MOD) v-=MOD; return *this;}
	mint& operator -= (mint y) {v-=y.v; if(v<0) v+=MOD; return *this;}
	mint& operator *= (mint y) {v=int32_t((1LL*v*y.v)%MOD); return *this;}
	friend mint operator + (mint x, mint y) {return x+=y;}
	friend mint operator - (mint x, mint y) {return x-=y;}
	friend mint operator * (mint x, mint y) {return x*=y;}
	friend mint pow (mint base, int expo) {
		expo %= (MOD-1);
		if(expo<0) expo+=(MOD-1);
		return internal_pow(base, expo);
	}
	private:
		int32_t v;
		friend mint internal_pow(mint base, int expo) {
			if(expo==0) return 1;
			return internal_pow(base * base, expo >> 1) * (expo & 1 ? base : 1);
		}
};
using mt1 = mint<998244353>;
using mt2 = mint<1000000007>;
#ifdef DEBUG
	#define debug if(1)
	#define RTEfind cout<<"RTE check (line "<<__LINE__<<")\n"
	#define state(...) do {cout<<"Line "<<__LINE__<<": "; printf(__VA_ARGS__);} while(0)
#else
	#define debug if(0)
	#define RTEfind 42
	#define state(...) 69
#endif
inline int readInt() {
    int x; cin >> x;
    return x;
}
mt19937 rng(steady_clock::now().time_since_epoch().count());
vector<ii> par[121010], ch[121010];
int qry(int x, int t) {
	return (*(--ub(all(par[x]),mp(t,121010LL)))).se;
}
int cc_sz(int x, int t) {
	return ub(all(ch[x]),mp(t,121010LL))-ch[x].begin();
}
void onion(int x, int y, int t) {
	x=par[x].back().se; y=par[y].back().se;
	if(x==y) return;
	if(sz(ch[x])>sz(ch[y])) swap(x,y);
	state("merge %lld and %lld at time %lld\n",x,y,t);
	for(auto i: ch[x]) {
		state("update %lld\n",i.se);
		ch[y].pb(t,i.se);
		while(par[i.se].back().fi==t) par[i.se].pop_back();
		par[i.se].pb(t,y);
	}
}
int32_t main() {
	#ifdef DEBUG
		auto programstarttime=high_resolution_clock::now();
	#else
		ios_base::sync_with_stdio(0);
		cin.tie(0);
	#endif
	int N = readInt();
	vector<pair<int,ii>> edge;
	REP(i,1,N+1) {
		par[i].pb(-1,i);
		ch[i].pb(-1,i);
	}
	REP(i,1,N) {
		int u = readInt(), v = readInt(); int w = readInt();
		edge.pb(w,mp(u,v));
	}
	sort(all(edge));
	for(auto i: edge) onion(i.se.fi,i.se.se,i.fi);
	int x = qry(1,121010);
	state("x=%lld\n",x);
	int remL = N;
	mt2 ans = 0;
	RREP(i,121010,0) {
		ii mx = mp(cc_sz(x,i-1),x);
		int nodes = sz(ch[x]);
		while(ch[x].back().fi==i) {
			int c = ch[x].back().se;
			ch[x].pop_back();
			if(qry(c,i-1)==c) mx=max(mx,mp(cc_sz(c,i-1),c));
		}
		debug if(mx.fi<nodes) state("for %lld, %lld nodes, remL=%lld, mx = (%lld,%lld)\n",i,nodes,remL,mx.fi,mx.se);
		mx.fi -= (nodes - remL);
		mx.fi = max((mx.fi<<1)-remL,1LL);
		if(remL-mx.fi) state("increase ans by 2^%lld * %lld = %lld\n",i,remL-mx.fi,pow(mt2(2),i)*(remL-mx.fi));
		ans+=pow(mt2(2),i)*(remL-mx.fi);
		remL=mx.fi; x=mx.se;
	}
	cout<<ll(ans);
	#ifdef DEBUG
		auto programendtime=high_resolution_clock::now();
		duration<long double, milli> programdur=programendtime-programstarttime;
		cout<<"\nProgram took "<<programdur.count()<<" milliseconds";
	#endif
}