#include <bits/stdc++.h>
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
ll mod = 998244353;
ll inf = 1e18;
const int maxn = 1e6+5;
const ll lg = 20;
mt19937 rng(chrono::system_clock::now().time_since_epoch().count());
//uniform_int_distribution<> dist(1, 2);
inline ld gen_random(ld l, ld r) {
    return uniform_real_distribution<ld>(l, r)(rng);
}

struct node{
	ll s, e, m, v = 0, sums = 0, sumf = 0, lazys = 0, lazyf = 0;
	node *l, *r;
	node(int _s, int _e){
		s = _s; e = _e; m = (s + e) / 2;
		if(s != e){
			l = new node(s, m);
			r = new node(m + 1, e);
		}
	}

    ll push() {
        if (lazyf != 0) {
            v += lazyf * sums;
            sumf += lazyf * (e - s + 1);
            if (s != e) {
                l->lazyf += lazyf;
                r->lazyf += lazyf;
            }
            lazyf = 0;
        }
        if (lazys != 0) {
            v += lazys * sumf;
            sums += lazys * (e - s + 1);
            if (s != e) {
                l->lazys += lazys;
                r->lazys += lazys;
            }
            lazys = 0;
        }
        return v;
    }
	
	void ups(ll x, ll y, ll nv){
        push();
		if(s == x && e == y) {
			lazys += nv;
			return;
		} 
		if(x > m) r->ups(x, y, nv);
		else if(y <= m) l->ups(x, y, nv);
		else l->ups(x, m, nv), r->ups(m + 1, y, nv);
        v = l->push() + r->push();
        sums = l->sums + r->sums;
	}

    void upf(ll x, ll y, ll nv) {
        push();
        if (s == x && e == y) {
            lazyf += nv;
            return;
        }
        if (x > m) r->upf(x, y, nv);
        else if (y <= m) l->upf(x, y, nv);
        else l->upf(x, m, nv), r->upf(m + 1, y, nv);
        v = l->push() + r->push();
        sumf = l->sumf + r->sumf;
    }
	
	ll qry(ll x, ll y){
		push();
		if (s == x && y == e) return v;
		if (y <= m) return l->qry(x, y);
		if (x > m) return r->qry(x, y);
        return l->qry(x, m) + r->qry(m + 1, y);
	}
	
} 	*root;

int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);

    int n, q;
    cin >> n >> q;

    root = new node(0, n - 1);
    rep(i, 0, n) {
        ll x; cin >> x;
        root->upf(i, i, x);
    }
    rep(i, 0, n) {
        ll x; cin >> x;
        root->ups(i, i, x);
    }

    while (q--) {
        int a; cin >> a;
        if (a == 1) {
            ll l, r, x;
            cin >> l >> r >> x;
            l--; r--;

            root->upf(l, r, x);
        }
        if (a == 2) {
            ll l, r, x;
            cin >> l >> r >> x;
            l--; r--;

            root->ups(l, r, x);
        }
        if (a == 3) {
            ll l, r;
            cin >> l >> r;
            l--; r--;

            cout << root->qry(l, r) << nl;
        }
    }

}

/*

*/