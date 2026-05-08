#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define f first
#define s second
#define ii pair<ll, ll>
#define iii tuple<ll, ll, ll>
#define vll vector<ll>
#define eb emplace_back

#define rep(i,a,b) for (ll i = (a); i<(b); i++)
#define reps(i,a,b,c) for (ll i = (a); i<=(b); i+=c)
#define backrep(i,a,b) for (ll i = (a); i>(b); i--)
#define backreps(i,a,b,c) for (ll i = (a); i>=(b); i-=c)
#define each(i,j) for (auto i : j)
#define all(x) (x).begin(), (x).end()


const ll MOD = 1e9+7;
const bool dbg = 1;
const bool tc = 0;


template<typename... Args>
void debug_print(const char* names, const Args&... args) {
    cout << "[" << names << "] = ";
    ((cout << args << " "), ...);  // fold works here
    cout << '\n';
}
#define debug(...) if(dbg) debug_print(#__VA_ARGS__, __VA_ARGS__)

/////////////////

const ll maxn = 5005;

vll bad[maxn]; // what i cannot go to?
ll dp[maxn]; // dp[node]
ll _minus[maxn]; // minus[node]
ll sum[maxn]; // sum for all l

void solve() {
	
	ll n, m, k;
	cin >> n >> m >> k;
	
	rep(i,0,k) {
		ll a, b;
		cin >> a >> b;
		bad[b].eb(a);
	}
	
	rep(i,1,n+1) {
		dp[i] = 1;
		sum[1] += dp[i];
		each(u,bad[i]) {
			_minus[u] += dp[i];
		}
	}
	
	rep(l,2,m+1) {
		
		rep(i,1,n+1) {
			
			dp[i] = sum[l-1] - _minus[i];
			if (dp[i] < 0) dp[i] += MOD;
			dp[i] %= MOD;
			sum[l] += dp[i];
			sum[l] %= MOD;

		}
				
		rep(i,1,n+1) {
			_minus[i] = 0;
		}
		
		rep(i,1,n+1) {
			
			each(u, bad[i]) {
				_minus[u] += dp[i];
				_minus[u] %= MOD;
			}
			
		}
		
	}
	
	cout << sum[m]%MOD;
	
    return;
}


int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
   
    ll t;
    if (tc) cin >> t;
    else t=1;
   
    while (t--) solve();
   
    return 0;
}
