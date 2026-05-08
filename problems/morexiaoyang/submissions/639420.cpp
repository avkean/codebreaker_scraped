#include <bits/stdc++.h>
using namespace std;
struct fw {
	int n;
	vector<int> v;
	fw(int _n): n(_n), v(_n+1,0) {}
	void up(int x, int u) {for(++x;x<=n;x+=(x&(-x))) v[x]+=u;}
	int bsta(int cnt) {
		// largest index st prefix sum <= cnt
		int ans = 0, cur = 0;
		for(int i=(1<<17);i;i>>=1) if((ans|i)<=n&&v[ans|i]+cur<=cnt) ans|=i, cur+=v[ans|i];
		return ans;
	}
};
int yes(fw &f1, fw &f2, int c1, int c2, int k) {
	int l1 = f1.bsta(k-1)+1;
	int r1 = f1.bsta(c1-k);
	int l2 = f2.bsta(k-1)+1;
	int r2 = f2.bsta(c2-k);
	if(max(l1,l2)>min(r1,r2)) return -1;
	return min(r1,r2);
}
void solve() {
	int n; cin >> n;
	vector<int> xs, ys;
	int x[n], y[n];
	for(int i=0;i<n;i++) {
		cin >> x[i] >> y[i];
		xs.push_back(x[i]);
		ys.push_back(y[i]);
	}
	sort(xs.begin(),xs.end());
	sort(ys.begin(),ys.end());
	xs.resize(unique(xs.begin(),xs.end())-xs.begin());
	ys.resize(unique(ys.begin(),ys.end())-ys.begin());
	fw f1(n), f2(n);
	vector<int> ans = {-1,0,0};
	vector<int> idx[n];
	int c1 = 0;
	for(int i=0;i<n;i++) {
		x[i]=lower_bound(xs.begin(),xs.end(),x[i])-xs.begin();
		y[i]=lower_bound(ys.begin(),ys.end(),y[i])-ys.begin();
		idx[x[i]].push_back(i);
		f2.up(y[i],1);
	}
	for(int i=0;i<n;i++) {
		int l = 0, h = (n / 4) + 1;
		while(h-l>1) {
			int m = (l + h) / 2;
			if(~yes(f1,f2,c1,n-c1,m)) l=m;
			else h=m;
		}
		ans = max(ans,{l,i,yes(f1,f2,c1,n-c1,l)});
		for(auto j: idx[i]) {
			f2.up(y[j],-1);
			f1.up(y[j],1);
			c1++;
		}
	}
	printf("%d\n%d %d\n",ans[0],xs[min(ans[1],int(xs.size())-1)],ys[min(ans[2],int(ys.size())-1)]);
}
main() {
	int t; cin >> t;
	while(t--) solve();
}