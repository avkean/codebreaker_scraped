#include <bits/stdc++.h>
using namespace std;
struct fenwick {
	int n;
	vector<int> fw;
	fenwick(int _n): n(_n+1), fw(_n+1,0) {}
	void update(int x, int v) {
		for(;x<n;x+=(x&(-x)))
			fw[x]+=v;
	}
	int query(int x) {
		int ans = 0;
		for(;x;x-=(x&(-x)))
			ans += fw[x];
		return ans;
	}
};
int main() {
	int n, m;
	cin >> n >> m;
	int l[n], r[n];
	fenwick f(m);
	vector<int> op[m+1];
	for(int i=0;i<n;i++) {
		cin >> l[i] >> r[i];
		op[(++r[i])-l[i]].push_back(i);
	}
	int ans = n;
	for(int i=1;i<=m;i++) {
		for(int j: op[i]) {
			ans--;
			f.update(l[j],1);
			f.update(r[j],-1);
		}
		int cur = ans;
		for(int j=i;j<=m;j+=i)
			cur+=f.query(j);
		cout << cur << "\n";
	}
}