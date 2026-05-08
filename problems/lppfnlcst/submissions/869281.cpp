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
// ll mod = 1e9 + 7;
ll mod = 998244353;
ll inf = 1e18;
const int maxn = 1e5+5;
const ll lg = 20;
mt19937_64 rng(chrono::system_clock::now().time_since_epoch().count());
//uniform_int_distribution<> dist(1, 2);
// inline ld gen_random(ld l, ld r) {
//     return uniform_real_distribution<ld>(l, r)(rng);
// }

int arr[50005];

struct node{
	ll s, e, m, v = 0;
	bool lazyset = 0;
	int setval = 0;
	int c0 = 0, c1 = 0;
	node *l, *r;
	node(int _s, int _e){
		s = _s; e = _e; m = (s + e) / 2;
		if(s != e){
			l = new node(s, m);
			r = new node(m + 1, e);
			c0 = l->c0 + r->c0;
        	c1 = l->c1 + r->c1;
		} else {
			v = arr[s];
			if (v == 0) c0 = 1;
			else c1 = 1;
		}
	}

	void applyset(int nv) {
		lazyset = true;
		setval = nv;
		if (nv == 1) {
			c1 = e - s + 1;
			c0 = 0;
		} else {
			c0 = e - s + 1;
			c1 = 0;
		}
	}
	
	void push() {
		if (s == e) return;
		if (lazyset) {
			l->applyset(setval);
			r->applyset(setval);
			lazyset = false;
			setval = 0;
		}
	}

	void rangeset(int x, int y, int nv) {
		if (s == x && e == y) {
			applyset(nv);
			return;
		}
		push();
		if (y <= m) l->rangeset(x, y, nv);
		else if (x > m) r->rangeset(x, y, nv);
		else l->rangeset(x, m, nv), r->rangeset(m + 1, y, nv);
		c0 = l->c0 + r->c0;
		c1 = l->c1 + r->c1;
	};
	
	int cnt0(int x, int y) {
		if (x == s && e == y) {
			return c0;
		}
		push();
		if (y <= m) return l->cnt0(x, y);
		if (x > m) return r->cnt0(x, y);
		return l->cnt0(x, m) + r->cnt0(m + 1, y);
	}
	
} 	*root;


int main(){ 
    ios::sync_with_stdio(0);
    cin.tie(0);

	int n, q, x;
	cin >> n >> q >> x;
	vector<int> a(n + 1);
	rep(i, 1, n + 1) {
		cin >> a[i];
	}
	vector<vector<int>> qry(q);
	rep(i, 0, q) {
		int x; cin >> x;
		if (x <= 2) {
			int l, r;
			cin >> l >> r;
			qry[i] = {x, l, r};
		} else {
			int l, r, a, d;
			cin >> l >> r >> a >> d;
			qry[i] = {x, l, r, a, d};
		}
	}

	auto check = [&](int v) { //will a[x] <= v
		rep(i, 1, n + 1) {
			arr[i] = (a[i] <= v ? 0 : 1);
		}
		root = new node(1, n);

		rep(i, 0, q) {
			if (qry[i].front() == 3) {
				int l = qry[i][1], r = qry[i][2], a = qry[i][3], d = qry[i][4];

				if (d == 0) {
					if (a <= v) root->rangeset(l, r, 0);
					else root->rangeset(l, r, 1);
				} else if (d > 0) {
					int n0; 
					if (a > v) {
						n0 = 0;
					} else if (a <= v) {
						int sx = (v - a) / d + 1;
						n0 = min(sx, r - l + 1);
					}
					if (n0 >= 1) {
						root->rangeset(l, l + n0 - 1, 0);
					}
					if (l + n0 <= r) {
						root->rangeset(l + n0, r, 1);
					}
				} else if (d < 0) {
					d = -d;
					int n1;
					if (a <= v) {
						n1 = 0;
					} else {
						int sx = (a - v - 1) / d + 1;
						n1 = min(sx, r - l + 1);
					}
					if (n1 >= 1) {
						root->rangeset(l, l + n1 - 1, 1);
					}
					if (l + n1 <= r) {
						root->rangeset(l + n1, r, 0);
					}
				}
			}
			if (qry[i].front() == 1) {
				int l = qry[i][1], r = qry[i][2];
				int c0 = root->cnt0(l, r);
				if (c0 >= 1) {
					root->rangeset(l, l + c0 - 1, 0);
				} 
				if (l + c0 <= r) {
					root->rangeset(l + c0, r, 1);
				}
			}
			if (qry[i].front() == 2) {
				int l = qry[i][1], r = qry[i][2];
				int c1 = (r - l + 1) - root->cnt0(l, r);
				if (c1 >= 1) {
					root->rangeset(l, l + c1 - 1, 1);
				}
				if (l + c1 <= r) {
					root->rangeset(l + c1, r, 0);
				}
			}
		}
		
		int val = root->cnt0(x, x);
		if (val == 1) return true; //means a[x] = 0
		else return false;
	};

	ll lo = -1e9 - 5e8 - 1;
	ll hi = 1e9 + 5e8;
	while (hi - lo > 1) {
		int mid = (hi + lo) / 2;
		if (check(mid)) {
			hi = mid;
		} else {
			lo = mid;
		}
	} 
	cout << hi;
}
/*


*/