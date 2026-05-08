#include <bits/stdc++.h>
using namespace std;
#pragma GCC target("avx2")
#pragma GCC optimize("O3")
#pragma GCC optimize ("unroll-loops")

#define int long long
#define pb emplace_back
#define mp make_pair
#define fi first
#define se second
#define pi pair<int,int>
#define FOR(a,b,i) for (int i=a;i!=b;a>b?i--:i++)
#define F0R(a,i) FOR(0,a,i)
#define sz(a) (int)(a).size()
#define all(a) (a).begin(), (a).end()
#define allr(a) (a), (a)+sizeof(a)/sizeof(a[0]) 
#define sq(a) (a)*(a)
#define tri(x) (x)*((x)+1)/2
#define abs(a) ((a) > 0 ? (a) : -(a))
#define ll long long 
#define endl '\n'
#define INF 1e9+5
#define LINF 1e18+5
#define yes cout<<"YES\n"
#define no cout<<"NO\n"
#define read(x) cin >> x
#define read2(x,y) cin >> x >> y
#define read3(x,y,z) cin >> x >> y >> z
#define read4(w,x,y,z) cin >> w >> x >> y >> z
#define show(x) cerr << #x << " is " << x << endl
#define show2(x,y) cerr << #x << " is " << x << " " << #y << " is " << y << endl
#define show3(x,y,z) cerr << #x << " is " << x << " " << #y << " is " << y << " " << #z << " is " << z << endl
#define show4(w,x,y,z) cerr << #w << " is " << w << " " << #x << " is " << x << " " << #y << " is " << y << " " << #z << " is " << z << endl
#define fastio ios::sync_with_stdio(false), cin.tie(0), cout.tie(0)
#define YES cout << "YES\n"
#define NO cout << "NO\n"
#define BAD cout << "-1\n"
mt19937 rng(chrono::system_clock::now().time_since_epoch().count());
const int MOD = 1000000007, MOD2 = 998244353;
int pow26[10000005];
void fix(int &x){
	x %= MOD;
	if (x < 0) x += MOD;
}
int exp(int a, int b){
	if (b == 0) return 1;
	else if (b == 1) return a;
	int half = exp(a, b / 2);
	half *= half; half %= MOD;
	if (b % 2) half *= a, half %= MOD;
	return half;
}
int inv(int x){
	return exp(x, MOD - 2);
}
void solve(){
	int n, ans = 0; cin >> n; 
	string s; cin >> s;
	int kmp[n];
	kmp[0] = 0;
	for (int i = 1; i < n; i++){
		int prev = kmp[i - 1];
		while (prev > 0 and s[prev] != s[i]){
			prev = kmp[prev - 1];
			//show(prev);
		}
		kmp[i] = prev;
		if (s[prev] == s[i]) kmp[i]++;
	}
	int cur = n;
	while (cur > 0){
		ans = (ans + pow26[cur]) % MOD2;
		cur = kmp[cur - 1];
		//show(cur);
	}
	cout << ans << '\n';
}
int32_t main(){
	fastio;
	int tc=1; // cin >> tc;
	pow26[0] = 1;
	for (int i = 1; i < 10000005; i++){
		pow26[i] = pow26[i - 1] * 26;
		pow26[i] %= MOD2;
	}
	while (tc--) solve();
}
