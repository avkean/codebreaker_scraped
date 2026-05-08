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
	ll s, e, m, v = -inf, lazy = 0;
    int idx; //argmax
	node *l, *r;
	node(int _s, int _e){
		s = _s; e = _e; m = (s + e) / 2;
        idx = s;
		if(s != e){
			l = new node(s, m);
			r = new node(m + 1, e);
		}
        if (s == 0) {
            v = 0;
        }
	}
	
	void up(ll x, ll y, ll nv){
        if (x > y) return;
		if(s == x && e == y) {
			lazy += nv; 
			return;
		} 
		if(x > m) r->up(x, y, nv);
		else if(y <= m) l->up(x, y, nv);
		else l->up(x, m, nv), r->up(m + 1, y, nv);
		v = max(l->val(), r->val());

        if (l->v >= r->v) idx = l->idx;
        else idx = r->idx;
	}
	
	ll val(){
		if(lazy == 0) return v;
		v += lazy;
		if(s != e){
			r->lazy += lazy;
			l->lazy += lazy;
		}
		lazy = 0;
		return v;
	}
	
	pll rmq(ll x, ll y){
		val();
		if(x == s && e == y) return {v, idx};
		if (y <= m) return l->rmq(x, y);
		if (x > m) return r->rmq(x, y);
        auto A = l->rmq(x, m);
        auto B = r->rmq(m + 1, y);
        return (A.ff >= B.ff) ? A : B;
	}
	
} 	*root;

int main(){ 
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, m;
    cin >> n >> m;
    vector<int> c(n + 1);
    vector<ll> v(n + 1);
    rep(i, 1, n + 1) {
        cin >> c[i] >> v[i];
    }

    vector<ll> dp(n + 1, -inf);
    dp[0] = 0;
    root = new node(0, n);
    vector<vector<pii>> col(n + 1); //decreasing value of (value, index) for each col
    set<int> cols; //contains latest pos for each col
    vector<int> upd(n + 1); //start from which point to update

    vector<int> best(n + 1, -1);
    ll best_ans = 0;
    int best_end = 0;

    rep(i, 1, n + 1) {
        if (col[c[i]].empty()) {
            cols.insert(i);
        } else {
            int j = col[c[i]].back().ss;
            cols.erase(j);
            cols.insert(i);
        }

        upd[i] = (col[c[i]].empty() ? 0 : col[c[i]].back().ss);
        root->up(upd[i], i - 1, v[i]);

        while (!col[c[i]].empty() && v[i] >= col[c[i]].back().ff) {
            auto [val, j] = col[c[i]].back();

            root->up(upd[j], upd[i] - 1, v[i] - val);
            upd[i] = upd[j];
            col[c[i]].pop_back();
        }
        col[c[i]].emplace_back(v[i], i);

        if (cols.size() == m) {

            tie(dp[i], best[i]) = root->rmq(0, *cols.begin() - 1);
            if (dp[i] > best_ans) {
                best_ans = dp[i];
                best_end = i;
            }

            ll cur = root->rmq(i, i).ff;
            root->up(i, i, dp[i] - cur);
        }
    }

    vector<char> ans(n + 1, 'X');
    int cur = best_end;
    while (cur > 0 && best[cur] != -1) {
        int p = best[cur];
        int l = p + 1, r = cur;

        vector<pll> bestc(m + 1, {-inf, -1});
        for (int i = l; i <= r; i++) {
            int cc = c[i];
            if (v[i] > bestc[cc].ff) bestc[cc] = {v[i], i};
        }

        for (int cc = 1; cc <= m; cc++) {
            int id = bestc[cc].ss;
            if (id != -1) ans[id] = 'O';
        }
        cur = p;
    }

    rep(i, 1, n + 1) cout << ans[i];

}
/*

*/