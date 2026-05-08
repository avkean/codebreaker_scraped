#include <bits/stdc++.h>
#define int long long

using namespace std;

#define findvec(xs, x) (find(all(xs), x) != xs.end())
#define all(arr) arr.begin(), arr.end()
#define allr(arr) arr.rbegin(), arr.rend()
#define len(v) (int) v.size()

#define vi vector<int>
#define vvi vector<vector<int>>
#define pii pair<int, int>
#define mp(a, b) make_pair(a, b)
#define ll long long

#define show(x) cerr << x << endl;
#define showvar(x) cerr << #x << " = " << x << endl;
#define showvec(a) cerr<<#a<<" = ";for(auto &x:a)cerr<<x<<' ';cerr<<endl;
#define ios ios_base::sync_with_stdio(0); cin.tie(0);
#define inp(a) int a ; cin >> a;
#define inps(s) string s; cin >> s;
#define inpc(c) char c; cin >> c;
#define print(a) cout << a << endl;
#define print2(a, b) cout << a << " " << b << endl;

#define MASK(n) (1LL << n)
#define BIT(mask, n) (mask & MASK(n))
#define BITON(mask, n) (mask | MASK(n))
#define BITOFF(mask, n) (mask & ~MASK(n))
#define BITFLIP(mask, n) (mask ^ MASK(n))


void solve() {
	inp(N) inp(Q) inp(M)
	bool arr[M] = {0};
	for (int i = 0; i < N; i++) {
		inp(a)
		arr[a] = true;
	}
	//showvec(arr)
	for (int i = 0; i < Q; i++) {
		inp(b)
		bool arr2[M] = {0};
		for (int a = 0; a < M; a++) {
			if (!arr[a]) continue;
			arr2[(a + b) % M] = true;
			arr2[(a - b + M) % M] = true;
		}
		for (int a = 0; a < M; a++) arr[a] = arr2[a];
	}
	int c = 0;
	for (bool b : arr) c += b;
	print(c)
}

signed main() {
	ios
	
	
	//inp(test)
	//while (test--) {
		solve();
	//}
	
	//cerr << clock() << "ms" << endl;
}
