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

struct node {
    int s, e, m, v;
    node *l, *r;
    node(int _s, int _e) {
        s = _s, e = _e, m = (s + e) / 2, v = e - s + 1;
        l = NULL;
        r = NULL;
    }

    void up(int pos) {
        if (s != e) {
            if (l == NULL) l = new node(s, m);
            if (r == NULL) r = new node(m + 1, e);
            if (pos <= m) {
                l->up(pos);
            } else {
                r->up(pos);
            }
        }
        v--;
    }

    int qry (int x) {    //find smallest j s.t. sum (1, j) == x
        if (s == e) return s;
        if (l == NULL) {
            if (x > m - s + 1) {
                if (r == NULL) r = new node(m + 1, e);
                return r->qry(x - (m - s + 1));
            } else {
                l = new node(s, m);
                return l->qry(x);
            }
        }

        if (x > l->v) {
            if (r == NULL) r = new node(m + 1, e);
            return r->qry(x - l->v);
        } else {
            return l->qry(x);
        }
    }
} *root;

int main(){ 
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, q;
    cin >> n >> q;
    root = new node(1, n);
    

    while (q--) {
        char c; cin >> c;
        int x; cin >> x;

        if (c == 'D') {
            int y = root->qry(x);
            root->up(y);
        } else {
            cout << root->qry(x) << nl;
        }
    }


}
/*

*/