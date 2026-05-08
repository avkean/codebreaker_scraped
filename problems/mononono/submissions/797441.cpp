#include <bits/stdc++.h>
using namespace std;
const int MAXN = 2'000'005;
int par[MAXN];
int sz[MAXN];
int st[MAXN];
int findSet(int x) {
	return par[x] = (par[x] == x ? x : findSet(par[x]));
}
void merge(int x, int y) {
	x = findSet(x);
	y = findSet(y);
	if(sz[x] > sz[y])
		swap(x, y);
	par[x] = y;
	sz[y] += sz[x];
}
int main() {
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	int n;
	cin >> n;
	int a[n];
	for(int i=0;i<n;i++) {
		cin >> a[i];
		a[i]--;
	}
	fill(sz,sz+n,1);
	iota(par,par+n,0);
	vector<int> v[n+1];
	for(int i=0;i<n;i++)
		v[0].push_back(a[i]);
	int ptr[n];
	memset(ptr,0,sizeof(ptr));
	for(int i=n;i--;) {
		int curSt = st[findSet(i)];
		while(findSet(v[curSt][ptr[curSt]]) != findSet(i))
			merge(v[curSt][ptr[curSt]++],i);
		v[++st[findSet(i)]].push_back(i);
		ptr[curSt]++;
	}
	for(int i=0;i<=n;i++)
		if(v[i].empty()) {
			cout << i - 1;
			return 0;
		}
	cout << n;
}