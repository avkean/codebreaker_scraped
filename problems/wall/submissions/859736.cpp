#include "wall.h"
#include <bits/stdc++.h>
using namespace std;

template<typename T>
ostream& operator<<(ostream& os, const vector<T>& v) {
    os << "[";
    for (int i = 0; i < v.size(); ++i) os << v[i] << (i == v.size() - 1 ? "" : ", ");
    return os << "]";
}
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
mt19937_64 rng(chrono::system_clock::now().time_since_epoch().count());
//uniform_int_distribution<> dist(1, 2);
// inline ld gen_random(ld l, ld r) {
//     return uniform_real_distribution<ld>(l, r)(rng);
// }

struct node{
	int s, e, m, v = 0, lazylo = 1e5, lazyhi = 0;
	node *l, *r;
	node(int _s, int _e){
		s = _s; e = _e; m = (s + e) / 2;
		if(s != e){
			l = new node(s, m);
			r = new node(m + 1, e);
		}
	}
	
	void up(ll x, ll y, int op, int nv){
		if(s == x && e == y) {
			if (op == 1) {
                lazyhi = max(lazyhi, nv);
                lazylo = max(lazylo, nv);
            } else {
                lazylo = min(lazylo, nv);
                lazyhi = min(lazyhi, nv);
            }
			return;
		}
        push();
		if(x > m) r->up(x, y, op, nv);
		else if(y <= m) l->up(x, y, op, nv);
		else l->up(x, m, op, nv), r->up(m + 1, y, op, nv);
	}
	
	void push(){
        if (s == e) {
            v = max(v, lazyhi);
            v = min(v, lazylo);
            return;
        }
		if(s != e){
			l->lazyhi = max(l->lazyhi, lazyhi);
            l->lazylo = max(l->lazylo, lazyhi);
            r->lazyhi = max(r->lazyhi, lazyhi);
            r->lazylo = max(r->lazylo, lazyhi);

            l->lazylo = min(l->lazylo, lazylo);
            l->lazyhi = min(l->lazyhi, lazylo);
            r->lazylo = min(r->lazylo, lazylo);
            r->lazyhi = min(r->lazyhi, lazylo);  
		}
		lazylo = 1e5;
        lazyhi = 0;
	}
	
	int qry(int x){
		push();
        if(s == e) return v;
		if (x <= m) return l->qry(x);
		if (x > m) return r->qry(x);
	}
	
} 	*root;



void buildWall(int n, int k, int op[], int l[], int r[], int h[], int ans[]){
    root = new node(0, n - 1);
    rep(i, 0, k) {
        root->up(l[i], r[i], op[i], h[i]);
    }
    rep(i, 0, n) {
        ans[i] = root->qry(i);
    }
    return;
}