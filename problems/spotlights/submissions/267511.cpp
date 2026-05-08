#include <bits/stdc++.h>
using namespace std;

#define int long long
#define pi pair<int, int>
#define pii pair<int, pi>
#define fi first
#define se second
#ifdef _WIN32
#define getchar_unlocked _getchar_nolock
#endif
mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

int A[1000005], B[1000005], C[1000005];
int ans = 1e18, n, r, c; pi fin = {0, 0};

pi inter(pi a, pi b){
	if(a.fi <= b.fi && a.se >= b.se)return b;
	if(b.fi <= a.fi && b.se >= a.se)return a;
	if(a.fi < b.fi && a.se < b.fi)return {-1, -1e9};
	if(b.fi < a.fi && b.se < a.fi)return {-1, -1e9};
	if(a.fi < b.fi)return {b.fi, a.se};
	else return {a.fi, b.se};
}

bool chk(int x){
	pi stuf = {-1e18, 1e18}, stuf2 = stuf;
	for(int i=1;i<=n;i++){
		int tmp = A[i] + B[i], tmp2 = B[i] - A[i];
		if(C[i] > x)return 0;
		int exp = x - C[i];
		//if(x == 7)cout << A[i] << ' ' << B[i] << ' ' << exp << '\n';
		stuf = inter(stuf, {tmp - exp, tmp + exp});
		if(stuf.fi > stuf.se)return 0;
		stuf2 = inter(stuf2, {tmp2 - exp, tmp2 + exp});
		if(stuf2.fi > stuf2.se)return 0;
	}
	if((stuf.fi + stuf2.fi)%2){
		if(stuf.fi < stuf.se)stuf.fi++;
		else if(stuf2.fi < stuf2.se)stuf2.fi++;
		else return 0;
	}
	fin = {(stuf.fi - stuf2.fi) / 2, (stuf.fi + stuf2.fi) / 2};
	return 1;
}


void solve(){
	cin >> r >> c >> n;
	for(int i=1;i<=n;i++)cin >> A[i] >> B[i] >> C[i];
	int lo = 0, hi = (int)1e18;
	while(lo <= hi){
		int mid = (lo + hi) >> 1;
		if(chk(mid))ans = mid, hi = mid - 1;
		else lo = mid + 1;
	}
	cout << fin.fi << ' ' << fin.se << ' ' << ans;
}

main(){
	ios::sync_with_stdio(0);cin.tie(0);
	int tc = 1;
	//cin >> tc;
	for(int tc1=1;tc1<=tc;tc1++){
		// cout << "Case #" << tc1 << ": ";
		solve();
	}
}
