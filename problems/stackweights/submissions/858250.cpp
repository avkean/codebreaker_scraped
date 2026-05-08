#include <bits/stdc++.h>
#define int long long
using namespace std;
typedef pair<int,int> pii;

struct node {
	int s,e,m,mn,mx,lazy;
	node *l = nullptr, *r = nullptr;
	node(int _s, int _e) {
		s=_s,e=_e,m=(s+e)/2;
		mn=0, mx=0, lazy=0;
	}
	
	void create() {
		if (s!=e) {
			l=new node(s,m);
			r=new node(m+1,e);
		}
	}
	
	void prop() {
		if(s==e) return;
		else {
			if(l==nullptr) create();
			if(lazy!=0) {
				l->push(lazy);
				r->push(lazy);
				lazy=0;
			}
		}
	}
	
	void push(int v) {
		mn+=v;
		mx+=v;
		lazy+=v;
	}
	
	pii query(int x, int y) {
		prop();
		if(x<=s && y>=e) return {mn, mx};
		if(y<=m) return l->query(x,y);
		if(x>=m+1) return r->query(x,y);
		return make_pair(min((l->query(x,y)).first,(r->query(x,y)).first), max((l->query(x,y)).second,(r->query(x,y)).second));
	}
	
	void update(int x, int y, int v) {
		if (x==s&&y==e) {
			push(v);
			return;
		}
		
		prop();
		if(y<=m)l->update(x,y,v);
		else if(x>m)r->update(x,y,v);
		else {
			l->update(x,m,v);
			r->update(m+1,y,v);
		}
		mn = min(l->mn,r->mn);
		mx = max(l->mx,r->mx);
	}
} *root;

signed main() {
	int n; cin>>n;
	root = new node(1, n);
	int side = 1, top = 0;
	for(int i=0;i<n;i++) {
		int c,s; cin>>c>>s;
		if(c > top) {
			top = c;
			side = s;
		}
		if(s==1) root->update(1,c,1);
		else root->update(1,c,-1);
		
		int mn = (root->query(1,n)).first;
		int mx = (root->query(1,n)).second;
		if(side==1) {
			if(mn>=0) cout<<">\n";
			else cout<<"?\n";
		}
		else {
			if(mx<=0) cout<<"<\n";
			else cout<<"?\n";
		}
	}
	return 0;
}
	
