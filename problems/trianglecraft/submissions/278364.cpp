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

int n, k;
int A[1000005], B[1000005], C[1000005];

void solve(){
	cin >> n >> k;
	for(int i=1;i<=k;i++){
		cin >> A[i] >> B[i];
		C[i] = n - A[i] - B[i];
	}
	sort(A+1, A+k+1);
	sort(B+1, B+k+1);
	sort(C+1, C+k+1);
	unsigned long long ans = 0, cur = 0;
	for(int i=1;i<=k;i++){
		ans += A[i] * (i - 1) - cur;
		cur += A[i];
	}
	cur = 0;
	for(int i=1;i<=k;i++){
		ans += B[i] * (i - 1) - cur;
		cur += B[i];
	}
	cur = 0;
	for(int i=1;i<=k;i++){
		ans += C[i] * (i - 1) - cur;
		cur += C[i];
	}
	ans -= k * (k - 1);
	cout << ans;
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
