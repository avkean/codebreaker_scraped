#include <bits/stdc++.h>
using namespace std;
struct dat {
	int st, nd, val;
	dat(int s, int e, int v): st(s), nd(e), val(v) {}
	dat operator + (dat b) {return dat((st==-1e9?b.st:st),(b.nd==-1e9?nd:b.nd),val+b.val+(nd==b.st));}
};
struct seg {
	int n, h;
	vector<dat> v;
	vector<int> lazy;
	seg(int _n): n(_n), h(32-__builtin_clz(n)), lazy(n,-1), v(2*n,dat(0,0,0)) {
		for(int i=0;i<n;i++) v[i+n]=dat(~i,~i,0);
		for(int i=n;--i;) v[i]=v[i<<1]+v[i<<1|1];
	}
	void calc(int x, int k) {
		if(~lazy[x]) v[x]=dat(lazy[x],lazy[x],k-1);
		else v[x]=v[x<<1]+v[x<<1|1];
	}
	void app(int x, int val, int k) {
		if(x<n) lazy[x] = val;
		v[x]=dat(val,val,k-1);
	}
	void build(int x) {
		int k = 2;
		for(x+=n;x>1;k<<=1) calc(x>>=1,k);
	}
	void push(int x) {
		int s = h, k = 1 << (h - 1);
		for(x+=n;s;--s,k>>=1) if(~lazy[x>>s]) {
			app((x>>s)<<1,lazy[x>>s],k);
			app((x>>s)<<1|1,lazy[x>>s],k);
			lazy[x>>s]=-1;
		}
	}
	void up(int l, int r, int val) {
		push(l);
		push(r-1);
		int l0=l, r0=r-1, k=1;
		for(l+=n,r+=n;l<r;l>>=1,r>>=1,k<<=1) {
			if(l&1) app(l++,val,k);
			if(r&1) app(--r,val,k);
		}
		build(l0);
		build(r0);
	}
	dat qry(int l, int r) {
		push(l);
		push(r-1);
		dat lft = dat(-1e9,-1e9,0), rgt = dat(-1e9,-1e9,0);
		for(l+=n,r+=n;l<r;l>>=1,r>>=1) {
			if(l&1) lft=lft+v[l++];
			if(r&1) rgt=v[--r]+rgt;
		}
		return lft+rgt;
	}
};
void solve() {
	int n, q;
	cin >> n >> q;
	int x[n], d[n], s[n], p[n], h[n];
	memset(x,0,sizeof(x));
	memset(d,0,sizeof(d));
	fill(s,s+n,1);
	for(int i=1,u,v;i<n;i++) {
		cin >> u >> v;
		u--; v--;
		x[u]^=v;
		x[v]^=u;
		d[u]++;
		d[v]++;
	}
	d[0]=0;
	// s = subtree size, p = preorder
	for(int i=0;i<n;i++) for(int j=i;d[j]==1;j=x[j]) {
		d[j]--;
		d[x[j]]--;
		x[x[j]]^=j;
		s[x[j]]+=s[j];
	}
	iota(d,d+n,0);
	sort(d,d+n,[&s](int a, int b){return s[a]>s[b];});
	p[0]=1;
	h[0]=0;
	for(int i=1;i<n;i++) {
		p[d[i]]=p[x[d[i]]]+1;
		h[d[i]]=h[x[d[i]]]+1;
		p[x[d[i]]]+=s[d[i]];
	}
	for(int i=0;i<n;i++) p[i]-=s[i];
	s[0]=0;
	for(int i=1;i<n;i++) s[d[i]]=(p[d[i]]==p[x[d[i]]]+1?s[x[d[i]]]:d[i]);
	seg thing(n);
	for(int i=0;i<q;i++) {
		int t, a, b;
		cin >> t >> a >> b;
		a--; b--;
		if(t==1) {
			while(s[a]!=s[b]) {
				if(h[s[a]]>h[s[b]]) swap(a,b);
				thing.up(p[s[b]],p[b]+1,i);
				b = x[s[b]];
			}
			if(h[a]>h[b]) swap(a,b);
			thing.up(p[a],p[b]+1,i);
		} else {
			dat lft = dat(-1e9,-1e9,0), rgt = dat(-1e9,-1e9,0);
			while(s[a]!=s[b]) {
				if(h[s[a]]<h[s[b]]) {
					rgt = thing.qry(p[s[b]],p[b]+1) + rgt;
					b = x[s[b]];
				} else {
					lft = thing.qry(p[s[a]],p[a]+1) + lft;
					a = x[s[a]];
				}
			}
			if(h[a]<h[b]) rgt=thing.qry(p[a],p[b]+1)+rgt;
			else lft=thing.qry(p[b],p[a]+1)+lft;
			swap(lft.st,lft.nd);
			cout << (lft+rgt).val << "\n";
		}
	}
}
int main() {
	int T;
	cin >> T;
	while(T--) solve();
}