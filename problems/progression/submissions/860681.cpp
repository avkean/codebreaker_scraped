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

struct info{
    ll pval, sval;   //values at the start of prefix, end of prefix
	int pcnt, scnt;	  //how long the chain is at the prefix/suffix values
	int cnt;          //max length of chain
    ll sum;
    int len;
    info(int x = 0) : pval(x), sval(x), sum(x), pcnt(1), scnt(1), cnt(1), len(1) {}
};
info merge(const info &a, const info &b) {
    info c;
	c.pval = a.pval;
	c.sval = b.sval;
    c.sum = a.sum + b.sum;
    c.len = a.len + b.len;

	c.pcnt = a.pcnt;
    if (a.pcnt == a.len && a.sval == b.pval) c.pcnt = a.len + b.pcnt;

    c.scnt = b.scnt;
    if (b.scnt == b.len && a.sval == b.pval) c.scnt = b.len + a.scnt;

    c.cnt = max(a.cnt, b.cnt);
    if (a.sval == b.pval) c.cnt = max(c.cnt, a.scnt + b.pcnt);
    return c;
}

struct node{
	int s, e, m, v;
    info a;
	node *l, *r;

    bool lazyset;
    ll setval;
    ll addval;

	node(int _s, int _e){
		s = _s; e = _e; m = (s + e) / 2; v = 0;
        lazyset = false;
        setval = 0; addval = 0;
		if(s != e){
			l = new node(s, m);
			r = new node(m + 1, e);
            a = merge(l->a, r->a);
		} else {
            a = info(0);
        }
	}

    void applyset(int nv) {
        lazyset = 1;
        setval = nv;
        addval = 0;

        int len = e - s + 1;
        a.len = len;
        a.pval = a.sval = nv;
        a.pcnt = a.scnt = a.cnt = len;
        a.sum = 1LL * nv * len;
        v = nv;
    }

    void applyadd(ll nv) {
        a.len = e - s + 1;
        a.pval += nv;
        a.sval += nv;
        a.sum += nv * (e - s + 1);

        if (lazyset) setval += nv;
        else addval += nv;
    }

    void push() {
        if (s == e) return;
        if (lazyset) {
            l->applyset(setval);
            r->applyset(setval);
            lazyset = false;
            setval = 0;
        }
        if (addval != 0) {
            l->applyadd(addval);
            r->applyadd(addval);
            addval = 0;
        }
    }

    void rangeset(int x, int y, ll nv) {
        if (s == x && e == y) {
            applyset(nv);
            return;
        }
        push();
        if (y <= m) l->rangeset(x, y, nv);
        else if (x > m) r->rangeset(x, y, nv);
        else l->rangeset(x, m, nv), r->rangeset(m + 1, y, nv);
        if (s != e) {
            a = merge(l->a, r->a);
        }
    }
	
	void rangeadd(int x, int y, ll nv){
		if (s == x && e == y) {
            applyadd(nv);
            return;
        }
        push();
        if (y <= m) l->rangeadd(x, y, nv);
        else if (x > m) r->rangeadd(x, y, nv);
        else l->rangeadd(x, m, nv), r->rangeadd(m + 1, y, nv);
        if (s != e) {
            a = merge(l->a, r->a);
        }
	}

    info query(int x, int y) {
        push();
        if (s == x && e == y) {
            return a;
        }
        if (y <= m) return l->query(x, y);
        if (x > m) return r->query(x, y);
        return merge(l->query(x, m), r->query(m + 1, y));
    }
	
	ll rangesum(int x, int y) {
        return query(x, y).sum;
    }
    ll rmq(int x, int y) {
        return query(x, y).cnt;
    }

} *root;

int main(){ 
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, q;
    cin >> n >> q;

    vector<ll> a(n + 1);
    rep(i, 1, n + 1) {
        cin >> a[i];
    }
    
    if (n >= 2) root = new node(2, n); //add point i, contains a[i] - a[i - 1]
    else root = NULL;
    rep(i, 2, n + 1) {
        root->rangeset(i, i, a[i] - a[i - 1]);
    }

    while (q--) {
        int tc; cin >> tc;
        int x, y; 
        cin >> x >> y;

        if (tc == 3) {
            if (x == y) cout << 1 << nl;
            else cout << root->rmq(x + 1, y) + 1 << nl;
        }
        if (tc == 1) {
            ll s, c;
            cin >> s >> c;

            if (x + 1 <= y) root->rangeadd(x + 1, y, c);
            if (x >= 2) root->rangeadd(x, x, s);
            if (y + 1 <= n) root->rangeadd(y + 1, y + 1, -s - (y - x) * c);
            if (x == 1) a[1] += s;
        }
        if (tc == 2) {
            ll s, c;
            cin >> s >> c;

            ll oldy = a[1] + (y == 1 ? 0 : root->rangesum(2, y));
            if (y + 1 <= n) {
                root->rangeadd(y + 1, y + 1, oldy - (s + (y - x) * c));
            }

            if (x + 1 <= y) root->rangeset(x + 1, y, c);
            if (x >= 2) {
                ll oldx = a[1] + root->rangesum(2, x);
                root->rangeadd(x, x, s - oldx);
            }
            
            if (x == 1) a[1] = s;
        }

    }

}
/*



*/