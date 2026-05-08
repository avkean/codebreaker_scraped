#define LOCAL
#include "bits/stdc++.h"
using namespace std;
#define FAST ios_base::sync_with_stdio(false); cin.tie(0);
#define LLINF ((long long) 1e18)//1234567890987654321
#define INF 1234567890ll
#define pb push_back
#define eb emplace_back
#define ins insert
#define f first
#define s second	
#define db 0
#define EPS (1e-7)    //0.0000001 the value
#define PI (acos((ld)-1.0))
#define MAXN (200002)
#define ll /*long long*/ int 
#define ld long double
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());    //can be used by calling rng() or shuffle(A, A+n, rng)
#define FOR(ii, ss, ee) for(ll ii = (ss); ii <= (ll)(ee); ++ii)
#define DEC(ii, ss, ee) for(ll ii = (ss); ii >= (ll)(ee); --ii)
#define space " "
#define cbr cerr << "hi\n"
#define mmst(x, v) memset((x), v, sizeof ((x)))
#define siz(x) ((ll)x.size())
#define ph push
#define btinpct(x) __builtin_popcountll((x))
#define MSB(bm) ((bm==0)?-1:(63-__builtin_clzll((bm))))
#define all(x) (x).begin(), (x).end()
#define lbd(x, y) lower_bound(all(x), y)
#define ubd(x, y) upper_bound(all(x), y)
typedef pair <ll, ll> pi;
typedef pair <ll, pi> spi;
typedef pair <pi, pi> dpi;
inline ll rand(ll x, ll y) { ++y; return (rng() % (y-x)) + x; } //inclusivesss
string to_string(char c) {string s(1,c);return s;}string to_string(bool b){return (b ? "true" : "false");}template <typename A, typename B>string to_string(pair<A, B> p) {return "(" + to_string(p.first) + ", " + to_string(p.second) + ")";}template <typename A>string to_string(A v) {bool first = true;string res = "{";for (const auto &x : v) {if (!first) {res += ", ";}first = false;res += to_string(x);}res += "}";return res;}void degug_out() { cerr << endl; }template <typename Head, typename... Tail>void degug_out(Head H, Tail... T) {cerr << " " << to_string(H);degug_out(T...);}inline ll gcd(ll a,ll b){if(a>b)swap(a,b);if(a==0)return b;return gcd(b%a,a);}
#ifdef LOCAL
// #define degug(...) cerr << "[" << #__VA_ARGS__ << "]:", degug_out(__VA_ARGS__)
#else
// #define degug(...) 663
#define cerr if(0)cout
#endif
#warning "// FOR has been inclusive now!!!!"
ll K,n,q,A[MAXN];ll ans;
// ld magic=(ld)3/(ld)4;
struct node { // range add, bsearch for largest index <= some value
	ll v, add;
	node *l,*r;
	node(ll _S,ll _E){
		v=-3*_S;add=0;
		l=r=0;
	}
	void createl(ll s,ll e) { ll m=(s+e)>>1; if(!l)l=new node(s,m); }
	void creater(ll s,ll e) { ll m=(s+e)>>1; if(!r)r=new node(m+1,e); }
	ll value(ll s,ll e) { if(add==0) return v;
		v+=add;
		if(s^e){
			createl(s,e); creater(s,e);
			l->add+=add;
			r->add+=add;
		}
		add=0;
		return v;
	}
	void update(ll s,ll e,ll x,ll y,ll nval){
		if(s==x&&e==y) {
			add+=nval;
			return;
		}
		ll m=(s+e)>>1;
		if(x>m){ creater(s,e); r->update(m+1,e,x,y,nval); }
		else if(y<=m) { createl(s,e); l->update(s,m,x,y,nval); }
		else { createl(s,e),creater(s,e); l->update(s,m,x,m,nval), r->update(m+1,e,m+1,y,nval); }
		v=max((l?l->value(s,m):-3*s),(r?r->value(m+1,e):-3*(m+1)));
// 		cnt=(l?l->cnt:0)+(r?r->cnt:0);
	}
// 	void set(ll x,ll nval) { value();
// 		if(s==e) {
// 			v=nval;if(nval==0)cnt=0; else cnt=1;
// 			return;
// 		}
// 		if(x>m) { creater(); r->set(x,nval); }
// 		else { createl(); l->set(x,nval); }
// 		v=max((l?l->value():-INF),(r?r->value():-INF));
// 		cnt=(l?l->cnt:0)+(r?r->cnt:0);	
// 	}
	ll rmq(ll s,ll e) {
		if(v+add < 0) return s-1;
		value(s,e);
		if(s==e) return s;
		ll m=(s+e)>>1;
		if(r && r->v+r->add >= 0) return r->rmq(m+1,e);
		else { return l->rmq(s,m); } 
	}
// 	ll val(ll x) { value();
// 		if(s==e)return v;
// 		if(x>m) return (r?r->val(x):-INF); else return (l?l->val(x):-INF);
// 	}
};
struct csh {
    static uint64_t splitmix64(uint64_t x) {
        // http://xorshift.di.unimi.it/splitmix64.c
        x += 0x9e3779b97f4a7c15;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
        x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
        return x ^ (x >> 31);
    }

    size_t operator()(uint64_t x) const {
        static const uint64_t FIXED_RANDOM = chrono::steady_clock::now().time_since_epoch().count();
        return splitmix64(x + FIXED_RANDOM);
    }
};
struct node1 {
	ll v1,v2,o1,o2;
	unordered_map<ll,ll,csh>mp;unordered_map<ll,ll,csh>in;
	node1 *l;
	vector<node*> v;
	node1(ll _S,ll _E){
		v1=-1, v2=-1, o1=o2=0; mp.clear();
		if(_S^_E) l=new node1(_S,(_E>>1));
		FOR(i,_S,_E) change(A[i],1,_E,i);
	}
	void update(ll e, ll x,ll nval,ll p) {
		if(x>e) return;
		change(p,-1,e,x);
		change(nval,1,e,x);
		if(1^e) l->update((e>>1),x,nval,p);
	}
	void change(ll nval,ll op,ll e,ll pos) { ll half=(e+1)>>1;
		if(op==-1) {
			--mp[nval]; ll lol=mp[nval]; v[in[nval]]->update(1,e,pos,e,-4);
			if(lol+1 == half) {
				if(v1==nval)v1=-1,o1=0; if(v2==nval)v2=-1,o2=0;
				if(v1==-1&&~v2) swap(v1,v2), swap(o1,o2);
			} else if(lol>=half) {
				if(nval==v1) --o1; else --o2;
			}
		} else { if(in.count(nval)==0) { v.pb(new node(1,e));in[nval]=siz(v)-1; } 
			++mp[nval]; ll lol=mp[nval]; v[in[nval]]->update(1,e,pos,e,4);
			if(lol>half) { if(nval==v1) ++o1; else ++o2;}
			else if(lol == half) {
				if(v1==-1) v1=nval, o1=half; else v2=nval, o2=half;
			}
		}
// 		if(o1<o2) swap(v1,v2),swap(o1,o2);
	}
	void rmq(ll s,ll e) {
		if(s==e) { ans=max(ans,(ll)1); return; }
		ll m=(e>>1); l->rmq(s,m);
		ll co1=l->o1, co2=l->o2;
		if(max(co1,co2)==0) return;
		//~ cerr<<s<<' '<<e<<' '<<"bruh\n";
		//~ FOR(i,m+1,e){
			//~ if(A[i]==l->v1) ++co1; else if(A[i]==l->v2) ++co2;
			//~ if(3*i <= max(co1,co2)*4) ans=max(ans,i);
		//~ }
		if(~l->v1) { ans=max(ans,v[in[l->v1]]->rmq(1,e)); }
		if(~l->v2) { ans=max(ans, v[in[l->v2]]->rmq(1,e)); }
	}
};

void part1() {
	node1 *seg=new node1(1,n);
	FOR(ii,1,q) { ll a,b; cin>>a>>b;
		seg->update(n,a,b,A[a]);
		A[a]=b;
		ans=0;
		seg->rmq(1,n);
		cout<<ans<<'\n';
	}
}
struct node2 {
	ll v1,v2,o1,o2;
	unordered_map<ll,ll,csh>mp;
	node2 *l;
	node2(ll _S,ll _E){
		v1=-1, v2=-1, o1=o2=0; mp.clear();
		if(_S^_E) l=new node2(_S,(_E>>1));
		FOR(i,_S,_E) change(A[i],1,_E);
	}
	void update(ll e, ll x,ll nval,ll p) {
		if(x>e) return;
		if(e^n) change(p,-1,e);
		if(e^n) change(nval,1,e);
		if(1^e) l->update((e>>1),x,nval,p);
	}
	void change(ll nval,ll op,ll e) { ll half=(e+1)>>1;
		if(op==-1) {
			--mp[nval]; ll lol=mp[nval];
			if(lol+1 == half) {
				if(v1==nval)v1=-1,o1=0; if(v2==nval)v2=-1,o2=0;
				if(v1==-1&&~v2) swap(v1,v2), swap(o1,o2);
			} else if(lol>=half) {
				if(nval==v1) --o1; else --o2;
			}
		} else {
			++mp[nval]; ll lol=mp[nval];
			if(lol>half) { if(nval==v1) ++o1; else ++o2;}
			else if(lol == half) {
				if(v1==-1) v1=nval, o1=half; else v2=nval, o2=half;
			}
		}
// 		if(o1<o2) swap(v1,v2),swap(o1,o2);
	}
	void rmq1(ll s,ll e) {
		if(s==e) { ++ans; return; }
		ll m=(e>>1); l->rmq1(s,m);
		ll co1=l->o1, co2=l->o2;
		if(max(co1,co2)==0) return;
		FOR(i,m+1,e){
			if(A[i]==l->v1) ++co1; else if(A[i]==l->v2) ++co2;
			if(3*i <= max(co1,co2)*4)++ans;
			if(3*e > (max(co1,co2)+(e-i))*4)break;
		}
		return;
	}
};
void part2() {
	node2 *seg=new node2(1,n);
	FOR(ii,1,q) { ll a,b; cin>>a>>b;
		seg->update(n,a,b,A[a]);
		A[a]=b;
		ans=0;
		seg->rmq1(1,n);
		cout<<ans<<'\n';
	}
}
int main()
{
	FAST
	cin>>K>>n>>q;
	FOR(i,1,n) cin>>A[i];
	// FOR(i,1,q) cin>>Q[i].f>>Q[i].s;
	if(K==1) part1();
	else part2();
}
/*
1 10 6
1 1 2 1 1 2 3 1 1 1
7 1
5 2
1 2
2 2
4 2
1 300
* 
1 10 1
1 1 2 1 1 2 3 1 1 1
7 1
*
1 10 1
2 2 2 2 2 2 1 1 1 1
4 2
* 
1 10 0
1 1 2 1 1 2 1 1 1 1
* 
* 
1 10 0
1 1 2 1 2 2 1 1 1 1
*/