#include <bits/stdc++.h>
#include "horses.h"
using namespace std;

void dbg_out() { cerr << endl; }
template<typename Head, typename... Tail>
void dbg_out(Head H, Tail... T) { cerr << ' ' << H; dbg_out(T...); }
#define dbg(...) cerr << "(" << #__VA_ARGS__ << "):", dbg_out(__VA_ARGS__)

typedef long long int ll;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
typedef long double ld;
//#define mp make_pair
#define pb push_back
#define eb emplace_back
#define ti tuple<ll,ll,ll>
#define vi vector<int>
#define ff first 
#define ss second
#define rep(i,a,b) for(ll i=(a); i<(b); i++)
#define repd(i,a,b) for(ll i=(a)-1; i!=(b)-1; i--)
#define all(x) x.begin(),x.end()
#define sz(a) ((int) (a).size())
#define me(a, x) memset(a, x, sizeof(a))
#define nl '\n'
#define cma <<','<<
ll mod = 1e9 + 7;
ll inf = 1e18;
const int maxn = 5e5+5;
const ll lg = 20;
mt19937 rng(chrono::system_clock::now().time_since_epoch().count());
//uniform_int_distribution<> dist(1, 2);
inline ld gen_random(ld l, ld r) {
    return uniform_real_distribution<ld>(l, r)(rng);
}

struct node{
	ll s,e,m,v;
	node *l, *r;
	node(int _s, int _e){
		s = _s; e = _e; m = (s + e) / 2; v = 0;
		if(s != e){
			l = new node(s, m);
			r = new node(m + 1, e);
		}
	}
	
	void up(int x, int nv){
		if(s == e) {v = nv; return;}
		if(x > m) r->up(x, nv);
		if(x <= m) l->up(x, nv);
		v = max(l->v, r->v);
	}
	
	ll rmq(int x, int y){
		if (s == x && e == y) return v;
		if (x > m) return r->rmq(x, y);
		if (y <= m) return l->rmq(x, y);
		return max(l->rmq(x, m), r->rmq(m + 1, y));
	}
	
} *root;

struct prod{
    ll s,e,m,v;
	prod *l, *r;
	prod(int _s, int _e){
		s = _s; e = _e; m = (s + e) / 2; v = 0;
		if(s != e){
			l = new prod(s, m);
			r = new prod(m + 1, e);
		}
	}
	
	void up(int x, int nv){
		if(s == e) {v = nv; return;}
		if(x > m) r->up(x, nv);
		if(x <= m) l->up(x, nv);
		v = (l->v) * (r->v) % mod;
	}
	
	ll val(int x, int y){
		if (s == x && e == y) return v;
		if (x > m) return r->val(x, y);
		if (y <= m) return l->val(x, y);
		return (l->val(x, m)) * (r->val(m + 1, y)) % mod;
	}
} *p;

set<int> s; //contains indices where x[i] > 1
int n, x[maxn], y[maxn];

ll solve() {
    ll best = 1;

    auto it = s.end();
    it--;
    while(true) {
        int curx = *it;
        if (curx == -1) {
            best = max(best, root->rmq(0, n - 1));
            return best;
        } else {
            best = max(best, root->rmq(curx, n - 1));
            best = best * x[curx];
            if (best > 1e9) {
                best %= mod;
                return p->val(0, curx - 1) * best % mod; 
            }
        }
        it--;
    }
}

int init(int N, int X[], int Y[]) {
    n = N;
    rep(i, 0, n) {
        x[i] = X[i];
        y[i] = Y[i];
    }

	p = new prod(0, n - 1);
    s.insert(-1);
    rep(i, 0, n) {
        p->up(i, x[i]);
        if (x[i] > 1) {
            s.insert(i);
        }
    }

    root = new node(0, n - 1);
    rep(i, 0, n) {
        root->up(i, y[i]);
    }
    return solve();
}

int updateX(int pos, int val) {	
    x[pos] = val;
    p->up(pos, val);
    if (val == 1) {
        s.erase(pos);
    } else {
        s.insert(pos);
    }
    return solve();
}

int updateY(int pos, int val) {
	y[pos] = val;
    root->up(pos, val);
    return solve();
}