#include <bits/stdc++.h>
using namespace std;
#define int long long
#define USACO 0
#define MAXN 121010 // what else would i choose as maxn?
int segMx[MAXN<<1];
void upMx(int x, int v) {
	for(segMx[x+=MAXN]=v;x>1;x>>=1) segMx[x>>1]=max(segMx[x],segMx[x^1]);
}
int qryMx(int l, int r) {
	int ans = 0;
	for(l+=MAXN,r+=MAXN;l<r;l>>=1,r>>=1) {
		if(l&1) ans = max(ans, segMx[l++]);
		if(r&1) ans = max(ans, segMx[--r]);
	}
	return ans;
}
int segSum[MAXN<<1];
void upSum(int x, int v) {
	for(segSum[x+=MAXN]=v;x>1;x>>=1) segSum[x>>1]=segSum[x]+segSum[x^1];
}
int qrySum(int l, int r) {
	int ans = 0;
	for(l+=MAXN,r+=MAXN;l<r;l>>=1,r>>=1) {
		if(l&1) ans += segSum[l++];
		if(r&1) ans += segSum[--r];
	}
	return ans;
}
#define dist(a,b) (abs(x[a]-x[b])+abs(y[a]-y[b]))
main() {
	if(USACO) {
		freopen("marathon.in","r",stdin);
		freopen("marathon.out","w",stdout);
	}
	int n, q; cin >> n >> q;
	int x[n], y[n];
	for(int i=0;i<n;i++) cin>>x[i]>>y[i];
	for(int i=0;i<n-1;i++) segSum[MAXN+i]=dist(i,i+1);
	for(int i=0;i<n-2;i++) segMx[MAXN+i]=dist(i,i+1)+dist(i+1,i+2)-dist(i,i+2);
	for(int i=MAXN-1;i;i--) segMx[i]=max(segMx[i<<1],segMx[i<<1|1]),segSum[i]=segSum[i<<1]+segSum[i<<1|1];
	int a, b, c; char d;
	while(q--) {
		cin >> d;
		if(d=='U') {
			cin >> a >> b >> c; --a;
			x[a]=b; y[a]=c;
			if(a<n-1) upSum(a,dist(a,a+1));
			if(a) upSum(a-1,dist(a,a-1));
			if(a<n-2) upMx(a,dist(a,a+1)+dist(a+1,a+2)-dist(a,a+2));
			if(a&&a<n-1) upMx(a-1,dist(a,a-1)+dist(a,a+1)-dist(a-1,a+1));
			if(a>1) upMx(a-2,dist(a-2,a-1)+dist(a,a-1)-dist(a,a-2));
		} else {
			cin >> a >> b;
			a--; b--;
			cout << qrySum(a,b) - qryMx(a,b-1) << "\n";
		}
	}
}