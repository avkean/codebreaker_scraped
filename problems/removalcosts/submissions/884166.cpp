#include <bits/stdc++.h>
using namespace std;
#define int long long
#define rep(i,s,n) for(int i=s;i<=n;i++)
#define vi vector<int>
#define pb push_back
#define pii pair<int,int>
#define eb emplace_back
#define fi first
#define se second
#define tup pair<int, pii>
const int N = 2e5 + 5;
const int M = 998244353;
vi f(N,1);
int fact(int a) {
	if(a<=1) return 1;
	return f[a]=(a*fact(a-1))%M;
}

void solve() {
	int n, ans=0; cin>>n;
	vi a(N), vec;
	vector<bool> b(N, 0);
	
	rep(i,1,n) {
		cin>>a[i];
		if(a[i]!=-1) {
			b[a[i]] = 1;
		}
		if(a[i]>i) ans = (ans + a[i]-i)%M;
	} 
	f[n]=fact(n);
	rep(i,1,n) if(!b[i]) vec.pb(i);
	sort(vec.begin(),vec.end(), greater<int>());
	int sz = vec.size();
	vi pre(N);
	if(sz>0) pre[0] = vec[0];
	rep(i,1,sz-1) pre[i] = pre[i-1]+vec[i];
	
	ans = (ans*f[sz])%M;
	//cout << "a: " << ans << " real: ";
	rep(i,1,n) {
		if(a[i]!=-1) continue;
		int lo = 0, hi = sz-1, res=-1;
		while(lo<=hi) {
			int mi = (lo+hi)>>1;
			if(vec[mi]>=i) {
				res = mi; lo=mi+1;
			} else hi = mi-1;
		}
		
		if(res>=0) ans = (ans + (((pre[res] - i*(res+1))%M)*f[sz-1])%M)%M;
	}
	
	cout << ans << "\n";
}

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int t;
    cin>>t;
    while(t--) {
		solve();
	}
    return 0;
}



