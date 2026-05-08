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

const ll maxn = 2005;

ll dp[maxn][maxn];

void solve() {
	
	
	ll n;
	cin >> n;
	
	ll arr[n];
	rep(i,0,n) cin >> arr[i];
	
	sort(arr, arr+n);
	
	rep(len,1,n+1) {
		rep(i,0,n-len+1) {
			
			if (len==1) dp[i][i] = 0;
			
			else {
				ll l=i, r=i+len-1;
				dp[l][r] = min(dp[l][r-1] + arr[r]-arr[l], dp[l+1][r] + arr[r]-arr[l]); 
			}
			
		}
	}
	
	cout << dp[0][n-1];
	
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
