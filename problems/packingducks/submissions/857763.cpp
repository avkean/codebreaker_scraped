#include <bits/stdc++.h>
using namespace std;
#define int long long
#define sz(x) (int)(x).size()
#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define fi first
#define se second
#define pb push_back
#define mp make_pair
#define show(x) cout << #x << " " << x << "\n";
#define showds(x) cout << #x << " "; for(auto y : x) cout << y << " "; cout << "\n";
typedef pair<int, int> ii;

bool cmp(pair<char, int> a, pair<char, int> b) {
	//if (a.fi==b.fi) return a.se<b.se;
	return a.se<b.se;
}

signed main() {
    ios_base::sync_with_stdio(false); cin.tie(0);
    int n, k; cin >> n >> k;
    int a[n];
    for (int i=0; i<n; i++) cin >> a[i];
    int b[k+1]={0}, mod=1000000007;
    b[0]=1;
    for (int i=0; i<n; i++) {
		for (int j=k-a[i]; j>=0; j--) {
			if (b[j]) b[j+a[i]]+=b[j]%mod, b[j+a[i]]%=mod;
		}
	}
	int ans=0;
	for (int i=0; i<=k; i++) ans+=b[i], ans%=mod;
	cout << ans;
    return 0;
}
