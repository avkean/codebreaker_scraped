#include <bits/stdc++.h>
#define int long long
using namespace std;
typedef pair<int,int> pii;

struct node {
	int s,e,m,val;
	node *l = nullptr, *r = nullptr;
	node(int _s, int _e) {
		s=_s, e=_e, m =(s+e)/2;
		val=INT_MAX;
	}
	
	void create() {
		if (s!=e) {
			l = new node(s,m);
			r = new node(m+1,e);
		}
	}
	
	int query(int x, int y) {
		if(s!=e && l==nullptr)create();
		if (x<=s && y>=e) return val;
		if (y<=m) return l->query(x,y);
		if (x>=m+1) return r->query(x,y);
		return min(l->query(x,y),r->query(x,y));
	}
	
	void update(int x, int v) {
		if(s==e) {
			val=v;
			return;
		}
		if(l==nullptr)create();
		if(x<=m)l->update(x,v);
		else r->update(x,v);
		val=min(l->val,r->val);
	}
} *root;


signed main() {
	ios_base::sync_with_stdio(false);
	cin.tie(nullptr);
	
    int n; cin>>n;
    vector<vector<int>> boxes(n);
    for(int i=0;i<n;i++) {
		int h,w,d; cin>>h>>w>>d;
		boxes[i] = {h,w,d};
		sort(boxes[i].begin(), boxes[i].end());
	}
	sort(boxes.begin(), boxes.end());
	
	root = new node(0,1e9);
	bool ans=false;
	int idx=0, prev=0;
	while(idx<n) {
		if(idx!=0 && boxes[idx][0]!=boxes[idx-1][0]) {
			for(int i=prev;i<idx;i++) {
				root->update(boxes[i][1],boxes[i][2]);
			}
			prev=idx;
		}
		
		if((root->query(0,boxes[idx][1]-1))<boxes[idx][2]) {
			ans=true;
			break;
		}
		idx++;
	}
	
	if(ans)cout<<"Yes";
	else cout<<"No";
    return 0;
}