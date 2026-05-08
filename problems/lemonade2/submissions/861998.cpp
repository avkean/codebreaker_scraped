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

int main(){ 
    ios::sync_with_stdio(0);
    cin.tie(0);

	int n; cin >> n;
	vector<int> a(n), b(n);
	rep(i, 0, n) {
		cin >> a[i] >> b[i];
	}

	int sum = accumulate(all(b), 0);
	if (sum % 3 != 0) {
		cout << -1;
		return 0;
	}

	int mx = sum / 3;

	vector dp(mx + 1, vector<int>(mx + 1, 1e9));
	dp[0][0] = 0;	//sum of 1st, 2nd
	rep(i, 0, n) {
		vector ndp(mx + 1, vector<int>(mx + 1, 1e9));

		rep(j, 0, mx + 1) rep(k, 0, mx + 1) {
			ndp[j][k] = min(ndp[j][k], dp[j][k] + (a[i] != 3));
		}

		for (int j = b[i]; j <= mx; j++) {
			rep(k, 0, mx + 1) {
				ndp[j][k] = min(ndp[j][k], dp[j - b[i]][k] + (a[i] != 1));
			}
		}
		for(int k = b[i]; k <= mx; k++) {
			rep(j, 0, mx + 1) {
				ndp[j][k] = min(ndp[j][k], dp[j][k - b[i]] + (a[i] != 2));
			}
		}
		dp = ndp;
	}
	cout << (dp[mx][mx] == 1e9 ? -1 : dp[mx][mx]);

}
/*


*/