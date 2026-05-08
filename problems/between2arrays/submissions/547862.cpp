#include <bits/stdc++.h>
using namespace std;

long long mean[3002], macks[3002];

long long bing[3002][3002];


long long find(long long a, long long b) {
	if (bing[a][b] != -1)
		return bing[a][b] % 998244353;
	long long ans = -1;
	if (b > macks[a]) {
		ans = find(a,macks[a]) % 998244353;
	} else if (b < mean[a]) {
		ans = 0;
	} else if (a == 0) {
		ans = (b-mean[a] + 1 ) % 998244353;
	} else {
		ans = (find(a-1, b) + find(a, b-1))% 998244353;
	}
	bing[a][b] = ans % 998244353;
	return ans;
}

int main() {
	ios::sync_with_stdio(false);
    cin.tie(nullptr);
	long long N; cin >> N;
	for (long long i = 0; i < N; i++) {
		long long b; cin >> b;
		mean[i] = b;
	}
	for (long long i = 0; i < N; i++) {
		long long b; cin >> b;
		macks[i] = b;
	}
	for (long long i = 0; i < 3002; i++) {
		for (long long j = 0; j < 3002; j++) {
			bing[i][j] = -1;
		}
	}
	cout << find(N-1, macks[N-1]);
}