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
#define ff first 
#define ss second
#define rep(i,a,b) for(ll i=(a); i<(b); i++)
#define all(x) x.begin(),x.end()
#define sz(a) ((int) (a).size())
#define nl '\n'
#define cma <<','<<
ll mod = 1e9 + 7;
ll inf = 1e18;
const int maxn = 1e5+5;
const ll lg = 20;
mt19937_64 rng(chrono::system_clock::now().time_since_epoch().count());
//uniform_int_distribution<> dist(1, 2);
// inline ld gen_random(ld l, ld r) {
//     return uniform_real_distribution<ld>(l, r)(rng);
// }

struct node{
	bool set = 0;
	ll s, e, m, sum = 0, lazy = 0, bestpref = 0;
	node *l, *r;
	node(int _s, int _e){
		s = _s; e = _e; m = (s + e)/2;
		l = nullptr;
		r = nullptr;
	}

	void applyset(ll nv) {
		set = 1;
		lazy = nv;
		sum = (e - s + 1) * nv;
		bestpref = max(0LL, sum);
	}
	
	void rangeset(ll x, ll y, ll nv){
		if(s == x && e == y) {
			applyset(nv);
			return;
		} 
		push();
		if(x > m) r->rangeset(x, y ,nv);
		else if(y <= m) l->rangeset(x, y, nv);
		else l->rangeset(x, m, nv), r->rangeset(m + 1, y, nv);

		bestpref = max(l->bestpref, l->sum + r->bestpref);
		sum = l->sum + r->sum;
	}
	
	void push(){
		if (s == e) return;
		if (l == nullptr) {
			l = new node(s, m);
			r = new node(m + 1, e);
		}

		if (set == 1) {
			l->applyset(lazy);
			r->applyset(lazy);
			set = 0;
			lazy = 0;
		}
	}
	
	ll qr(ll x, ll y, ll v){ //find smallest z such that sum from x to z > v
		push();
		if(x == s && e == y) {
			if (bestpref <= v) {
				return y + 1;
			}
			if (s == e) {
				return s;
			}
			if (l->bestpref > v) {
				return l->qr(x, m, v);
			} else {
				return r->qr(m + 1, y, v - l->sum);
			}
		}
		// if (y <= m) return l->qr(x, y, v);
		// if (x > m) return r->qr(x, y, v);
	}
	
} *root;

int main(){ 
    ios::sync_with_stdio(0);
    cin.tie(0);

	int n; cin >> n;
	root = new node(1, n);

	char tc;
	cin >> tc;
	while (tc != 'E') {
		if (tc == 'Q') {
			ll x; cin >> x;

			int id = root->qr(1, n, x);
			cout << id - 1 << nl;
		} else if (tc == 'I') {
			int l, r, x;
			cin >> l >> r >> x;
			root->rangeset(l, r, x);
		}

		cin >> tc;
	}
}
/*


*/