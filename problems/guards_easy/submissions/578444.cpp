// 69 lines!
#include <bits/stdc++.h>
using namespace std;
//#define int __int128
#define int unsigned long long
#pragma GCC optimize("O3")
using ii = pair<int,int>;
ii dp[101210]; int pre[101210];
int lamb, n;
inline int f(int x, int y) {return (y==n+1?101210-x:dp[x].first + (y - x) * (pre[y] - pre[x]));}
struct node{
    int s, e, m; // Is [s, e)
    int sth;
    node *l, *r;
    node(int _s, int _e): s(_s), e(_e), m(_s+_e>>1), sth(0) {
    	if(_e-_s>1) {
			l = new node(s,m);
			r = new node(m,e);
		}
    }
    void update(int nl) {
        bool lft = f(nl,s) < f(sth,s), mid = f(nl,m) < f(sth,m), rgt = f(nl,e) < f(sth,e);
        if(mid) swap(nl, sth);
        if(e - s == 1 || lft == rgt) return;
        if(lft != mid) l->update(nl);
        else r->update(nl);
    }
    ii query(int x) {
        if(e - s == 1) return {f(sth,x),dp[sth].second};
        if(x < m) return min(ii(f(sth,x),dp[sth].second), l->query(x));
        return min(ii(f(sth,x),dp[sth].second), r->query(x));
    }
	void clr() {
		sth = 0;
		if(e-s>1) {
			l->clr();
			r->clr();
		}
	}
} *root;
ii comp() {
	root->clr();
	dp[0] = make_pair(0,0);
	for(int i=1;i<=n;++i) {
		dp[i] = root->query(i);
		dp[i].first+=lamb;
		++dp[i].second;
		root->update(i);
	}
	return dp[n];
}
signed main() {
	ios_base::sync_with_stdio(0); cin.tie(0);
	long long N,G; cin >> N >> G;
	if(G==1) {
		int sum = 0;
		for(int i=0;i<N;i++) {cin>>G; sum+=G;}
		cout << sum * N << "\n";
		return 0;
	}
	n=N;int g=G;
	root = new node(1,n+1);
	for(int i=1;i<=n;++i) {long long hi; cin >> hi; pre[i]=pre[i-1]+hi;}
	int l = -1, r = 5.12e18; // n * (n/2) * a
	while(r-l>1) {
		lamb = l+r>>1;
		if(comp().second <= g) r=lamb;
		else l=lamb;
	}
	lamb = r;
	cout<<(long long)(comp().first - g * r);
}