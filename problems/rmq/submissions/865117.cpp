#include <bits/stdc++.h>
#define int long long
using namespace std;
typedef pair<int,int> pii;

struct node {
	int s,e,m,val;
	node *l, *r;
	node(int _s, int _e) {
		val=0;
		s=_s, e=_e;
		m = (_s+_e)/2;
		if (s!=e) {
			l = new node(_s,m);
			r = new node(m+1,_e);
		}
	}
	
	int query(int x, int y) {
		if (x<=s && y>=e) return val;
		if (y<=m) return l->query(x,y);
		if (x>=m+1) return r->query(x,y);
		return min(l->query(x,y),r->query(x,y));
	}
	
	void update(int p, int v) {
		if (s==e) {
			val=v;
			return;
		}
		else if (p<=m) l->update(p,v);
		else if (p>m) r->update(p,v);
		val=min(l->val, r->val);
	}
	
	int bsta(int x, int y, int v) {
		if (s==e) {
			if(val<=v) return s;
			else return -1;
		}
		if (x<=m&&l->val<=v) {
			int ans = l->bsta(x,y,v);
			if(ans!=-1) return ans;
		}
		if (y>m&&r->val<=v) {
			return r->bsta(x,y,v);
		}
		return -1;
	}
} *root;

signed main() {
	int n,m; cin>>n>>m;
	vector<int> ans(n);
	vector<vector<pii>> starts(n), ends(n);
	vector<int> minval; minval.assign(n,0);
	vector<pair<int,pii>> ranges;
	for(int i=0;i<m;i++) {
		int l,r,x; cin>>l>>r>>x;
		starts[l].push_back({r,x});
		ends[r].push_back({l,x});
		ranges.push_back({x,{l,r}});
	}
	
	multiset<int> s;
	for(int i=0;i<n;i++) {
		for(pii range: starts[i]) {
			s.insert(range.second);
		}
		if(!s.empty()) {
			minval[i] = *(--s.end());
		}
		for(pii range: ends[i]) {
			s.erase(s.find(range.second));
		}
	}
	
	root = new node(0,n-1);
	for(int i=0;i<n;i++) root->update(i,minval[i]);
	vector<int> l, r; l.assign(n,0); r.assign(n,n-1);
	for(int i=0;i<m;i++) {
		int x=ranges[i].first, s=ranges[i].second.first, e=ranges[i].second.second;
		l[x]=max(l[x],s);
		r[x]=min(r[x],e);
	}
	
	for(int i=0;i<n;i++) {
		int pos=root->bsta(l[i],r[i],i);
		if(pos==-1) {
			for(int j=0;j<n;j++)cout<<-1<<" ";
			return 0;
		}
		else {
			root->update(pos,INT_MAX);
			ans[pos]=i;
		}
	}
	//for(int i=0;i<n;i++) cout<<minval[i]<<" ";
	for(int i=0;i<n;i++) cout<<ans[i]<<" ";
}
