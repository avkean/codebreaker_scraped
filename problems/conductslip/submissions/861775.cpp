#include <bits/stdc++.h>
using namespace std;

template<typename T>
ostream& operator<<(ostream& os, const vector<T>& v) {
    os << "[";
    for (int i = 0; i < v.size(); ++i) os << v[i] << (i == v.size() - 1 ? "" : ", ");
    return os << "]";
}
// void dbg_out() { cerr << endl; }
// template<typename Head, typename... Tail>
// void dbg_out(Head H, Tail... T) { cerr << ' ' << H; dbg_out(T...); }
// #define dbg(...) cerr << "(" << #__VA_ARGS__ << "):", dbg_out(__VA_ARGS__)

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


int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	
	ll c, l, k;
	cin >> c >> l >> k;

	vector<ll> n(l), h(l);
	rep(i, 0, l) cin >> n[i];
	rep(i, 0, l) cin >> h[i];

	vector<ll> hak, hbk; //h values for the N above k, otherwise below k
	rep(i, 0, l) {
		if (n[i] < k) {
			hbk.push_back(h[i]);
		} else {
			hak.push_back(h[i]);
		}
	}
	sort(all(hbk), greater<ll>());
	sort(all(hak), greater<ll>());

	int s1 = sz(hak);
	int s2 = sz(hbk);
	vector<ll> pak(s1 + 1), pbk(s2 + 1);
	rep(i, 1, s1 + 1) {
		pak[i] = pak[i - 1] + hak[i - 1];
	}
	rep(i, 1, s2 + 1) {
		pbk[i] = pbk[i - 1] + hbk[i - 1];
	}

	vector<ll> s(c + 1);
	rep(i, 0, c + 1) cin >> s[i];
	
	ll ans = -inf;
	rep(i, 0, s2 + 1) { //choose i which are below k
		if (c - i > s1) continue;
		if (i > c) continue;

		ll val = pak[c - i] + pbk[i] - s[i];
		ans = max(ans, val);
	}
	cout << ans;

}

/*

*/