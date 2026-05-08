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
#define reps(i,a,b) for (ll i = (a); i<=(b); i++)
#define backrep(i,a,b) for (ll i = (a); i>(b); i--)
#define backreps(i,a,b) for (ll i = (a); i>=(b); i--)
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
 
/////////////////////////////////////
 
const ll maxn = 1e5+23;
ll dp[maxn], arr[maxn];

void solve() {
	
	ll n;
	cin >> n;
	
	rep(i,0,n) {
		ll a;
		cin >> a;
		arr[a] += a;
	}
	
	dp[1] = arr[1];
	rep(i,2,maxn) {
		dp[i] = max(dp[i-1], dp[i-2] + arr[i]);
	}
	
	cout << dp[maxn-1];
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
