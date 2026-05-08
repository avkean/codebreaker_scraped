#include <bits/stdc++.h>
using namespace std;
#pragma GCC optimize("O3")
#include <ext/pb_ds/assoc_container.hpp>
using namespace __gnu_pbds;
struct fenwick {
	int n;
	gp_hash_table<int,int> v;
	fenwick(int _n): n(_n+1) {}
	void inc(int x) {for(;x<n;x+=(x&(-x))) ++v[x];}
	int qry(int x) {
		int ans = 0;
		for(;x;x-=(x&(-x))) ans+=v[x];
		return ans;
	}
};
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
int main() {
	int n = readInt(); int m = readInt();
	int a[n][m];
	for(int i=0;i<n;i++) for(int j=0;j<m;j++) a[i][j]=readInt();
	long long ans = 1LL * n * m * (n-1) * (m+1) / 4;
	fenwick fw(1'000'000'000);
	for(int i=n;i--;) {
		for(int j=0;j<m;j++) ans += fw.qry(a[i][j]);
		for(int j=0;j<m;j++) fw.inc(a[i][j]);
	}
	cout << ans;
}