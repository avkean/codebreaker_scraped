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

struct Line {
    ll k, m;
    int id;
    ll f(ll x) { return k * x + m; }
};
//calculates maximum
// slopes and query points are increasing
struct monotoneCHT {
  	vector<Line> q;
    int h = 0;

    ld isect(Line a, Line b) {
        return (ld)(b.m - a.m) / (a.k - b.k);
    }

    void add(ll k, ll m, int id) {
        if (!q.empty() && q.back().k == k) {
            if (m <= q.back().m) return;
            q.pop_back();
            if (h >= sz(q)) h = max(0, sz(q) - 1);
        }
        Line l = {k, m, id};
        while (sz(q) - h >= 2 && isect(q[sz(q) - 2], q.back()) >= isect(q.back(), l)) {
            q.pop_back();
        }
        q.pb(l);
    }

    pll query(ll x) {
        while (sz(q) - h >= 2 && q[h].f(x) <= q[h + 1].f(x)) {
            h++;
        }
        return {q[h].f(x), q[h].id};
    }
};


int main(){ 
    ios::sync_with_stdio(0);
    cin.tie(0);

	int n, k;
	cin >> n >> k;
	
	vector<ll> a(n + 1);
	vector<ll> p(n + 1);
	rep(i, 1, n + 1) {
		cin >> a[i];
		p[i] = p[i - 1] + a[i];
	}

	vector dp(2, vector<ll>(n + 1, 0));
	rep(i, 1, n + 1) {
		dp[1][i] = p[i] * (p[n] - p[i]); 		//1 cut after the index 
	}
	vector<vector<int>> ptr(k + 2, vector<int>(n + 1));

	rep(j, 2, k + 2) {
		int cur = j % 2;
		int prev = 1 - cur;

		monotoneCHT ch;
		ch.add(p[j - 1], dp[prev][j - 1] - p[n] * p[j - 1], j - 1);
		for (int i = j; i <= n; i++) {
			dp[cur][i] = ch.query(p[i]).ff - p[i] * p[i] + p[n] * p[i];
			ptr[j][i] = ch.query(p[i]).ss;

			ch.add(p[i], dp[prev][i] - p[n] * p[i], i);
		}
	}

	cout << dp[(k + 1) % 2][n] << nl;

	int cur = n;
	for (int i = k + 1; i >= 2; i--) {
		cur = ptr[i][cur];
		cout << cur << " ";
	}

}
/*
dp[i][k] = max for k cuts, where kth cut is after index i (considers all n elements)


*/