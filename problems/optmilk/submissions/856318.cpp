#include <bits/stdc++.h>
using namespace std;
#define int long long
typedef pair<int,int> pii;


struct node {
	int s,e,m;
	int no_l, no_r, no_both, has_both; 
	node *l, *r;
	node(int _s, int _e) {
		s=_s, e=_e, m=(s+e)/2;
		no_l = 0;
		no_r = 0;
		no_both = 0;
		has_both = 0;
		if(s!=e) {
			l=new node(s,m);
			r=new node(m+1,e);
		}
	}
	
	void update(int x, int v) {
		if(s==e) {
			no_l=0;
			no_r=0;
			no_both=0;
			has_both=v;
			return;
		}
		if(x<=m) l->update(x,v);
		else r->update(x,v);
		vector<int> a = {l->no_l, l->no_r, l->no_both, l->has_both};
		vector<int> b = {r->no_l, r->no_r, r->no_both, r->has_both};
		vector<int> res = merge(a, b);
		no_l = res[0], no_r = res[1], no_both = res[2], has_both = res[3];
	}
	
	vector<int> query(int x, int y) {
		if(s==x && e==y) {
			vector<int> res = {no_l, no_r, no_both, has_both};
			return res;
		}
		else if(y<=m) return l->query(x,y);
		else if(x>m) return r->query(x,y);
		return merge(l->query(x,m), r->query(m+1,y));
	}
	
	vector<int> merge(vector<int> a, vector<int> b) {
		int nl = max(a[0] + b[0], a[2] + b[3]);
		int nr = max(a[1] + b[1], a[3] + b[2]);
		int nb = max(a[0] + b[2], a[2] + b[1]);
		int hb = max(a[1] + b[3], a[3] + b[0]);
		vector<int> res = {nl, nr, nb, hb};
		return res;
	}
} *root;

signed main() {
	ios::sync_with_stdio(0);
	cin.tie(nullptr);
	
	int n,q; cin>>n>>q;
	root = new node(0,n-1);
	for(int i=0;i<n;i++) {
		int x; cin>>x;
		root->update(i,x);
	}
	
	int ans=0;
	for(int i=0;i<q;i++) {
		int x,y; cin>>x>>y; x--;
		root->update(x,y);
		ans+=(root->query(0,n-1))[3];
	}
	
	cout<<ans<<"\n";
    return 0;
}