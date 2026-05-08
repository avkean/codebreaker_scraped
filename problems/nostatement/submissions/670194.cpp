#include <bits/stdc++.h>
using namespace std;
#define int long long
inline int readInt() {
    int x = 0;
    char ch = getchar();
    while (ch < '0' || ch > '9') ch = getchar_unlocked();
    while (ch >= '0' && ch <= '9'){
		x = (x << 3) + (x << 1) + ch - '0';
		ch = getchar_unlocked();
	}
    return x;
}

signed main() {
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
	int tc = readInt();
	int MAXN = 40000005;
	bool sieve[MAXN];
	vector<int> primes;
	for (int i = 0; i < MAXN; i++) sieve[i] = false;
	for (int i = 2; i < MAXN; i++) {
		if (sieve[i]) continue;
		primes.push_back(i);
		long long tmp = i*i;
		if (i >= MAXN) continue;
		for (int j = i*i; j < MAXN; j+=i) sieve[j] = true;
	}
	while (tc--) {
		int n = readInt(), m = readInt();
		assert (n < MAXN);
		int c = upper_bound(primes.begin(), primes.end(), n)-primes.begin();
		if (c < m) cout << -1 << '\n';
		else cout << primes[c-m] << '\n';
	}
}