#include <bits/stdc++.h>
#define int long long
#define pi pair <int, int>
#define ppi pair <pi, int>
#define mp make_pair
#define fi first
#define se second
#define pb push_back
#define all(x) x.begin(), x.end()
#define debug(x) cout << #x << ": " << x << '\n'
#define debug2(x, y) cout << #x << ": " << x << ' ' << #y << ": " << y << '\n'
#define debug3(x, y, z) cout << #x << ": " << x << ' ' << #y << ": " << y << ' ' << #z << ": " << z << '\n'
#define debug4(x, y, z, w) cout << #x << ": " << x << ' ' << #y << ": " << y << ' ' << #z << ": " << z << ' ' << #w << ": " << w << '\n'
using namespace std;
mt19937_64 rng(chrono::system_clock::now().time_since_epoch().count());
const int inf = 1000000000000000000, mod = 1000000007;
int r[200005], l[200005], c[200005], v[200005], d[200005];
int pwr[200005];
int getroot(int x){
	if(x == r[x]) return x;
	else return r[x] = getroot(r[x]);
}
signed main(){
	ios::sync_with_stdio(0), cin.tie(0);
	int n; cin >> n;
	pwr[0] = 1;
	for(int i = 1; i < 200005; i++) pwr[i] = (pwr[i-1] * 2) % mod;
	for(int i = 1; i <= n; i++) cin >> c[i];
	for(int i = 1; i <= n; i++) cin >> v[i];
	for(int i = 1; i <= n; i++) cin >> l[i];
	for(int i = 1; i <= n; i++) r[i] = i;
	for(int i = 1; i <= n; i++){
		if(i - l[i] > 0){
			int x = getroot(i - l[i]);
			if((d[i-l[i]] + 1) >= log2(v[i]) or (d[i-l[i]] + 1 < log2(v[i]) and (long double) (v[i] / v[x]) < (1ll << (d[i-l[i]] + 1)))){
				r[i] = x;
				d[i] = d[i-l[i]] + 1;
				c[x] += (c[i] * pwr[d[i]]) % mod;
				c[x] %= mod;
			}
		}
	}
	//for(int i = 1; i <= n; i++) cout << r[i] << ' ' << d[i] << '\n';
	int ans = 0;
	for(int i = 1; i <= n; i++) if(i == r[i]) ans = (ans +  v[i] * c[i]) % mod;
	cout << ans;
}
