// hope O(16*N*log1e9) passes
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define range(x,l,r) ((x)>=(l) && (x)<=(r))
bool col(int k, int d, vector<int> &x, vector<int> &y) {
	int n = x.size();
	int mnX=2e9,mxX=-2e9,mnY=2e9,mxY=-2e9;
	for(int i=0;i<n;i++) {
		mnX=min(mnX,x[i]);
		mxX=max(mxX,x[i]);
		mnY=min(mnY,y[i]);
		mxY=max(mxY,y[i]);
	}
	if(mxX-mnX<=d && mxY-mnY<=k*d) return 1;
	if(mxX-mnX<=k*d && mxY-mnY<=d) return 1;
	if(k==1) return 0;
	int lX=mnX,lY=mnY;
	vector<int> xx, yy;
	for(int i=0;i<n;i++) if(!(range(x[i],lX,lX+d)&&range(y[i],lY,lY+d))) xx.push_back(x[i]),yy.push_back(y[i]);
	if(col(k-1,d,xx,yy)) return 1;
	xx.clear(),yy.clear();
	lX=mnX,lY=mxY-d;
	for(int i=0;i<n;i++) if(!(range(x[i],lX,lX+d)&&range(y[i],lY,lY+d))) xx.push_back(x[i]),yy.push_back(y[i]);
	if(col(k-1,d,xx,yy)) return 1;
	xx.clear(),yy.clear();
	lX=mxX-d,lY=mxY-d;
	for(int i=0;i<n;i++) if(!(range(x[i],lX,lX+d)&&range(y[i],lY,lY+d))) xx.push_back(x[i]),yy.push_back(y[i]);
	if(col(k-1,d,xx,yy)) return 1;
	xx.clear(),yy.clear();
	lX=mxX-d,lY=mnY;
	for(int i=0;i<n;i++) if(!(range(x[i],lX,lX+d)&&range(y[i],lY,lY+d))) xx.push_back(x[i]),yy.push_back(y[i]);
	if(col(k-1,d,xx,yy)) return 1;
	return 0;
}
main() {
	int n; cin >> n;
	vector<int> x(n),y(n);
	for(int i=0;i<n;i++) cin>>x[i]>>y[i];
	int l = -1, r = 2e9;
	while(r-l>1) {
		int m = l+r>>1;
		if(col(3,m,x,y)) r=m;
		else l=m;
	}
	cout << r;
}