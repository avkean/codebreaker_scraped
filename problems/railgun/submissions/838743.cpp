#include <bits/stdc++.h>
#define int long long
using namespace std;
typedef pair<int,int> pii;

bool cmp(pii r1, pii r2) {
	return r2.second-r2.first > r1.second-r1.first;
}

struct node {
	int s,e,m,val,lazy;
	node *l = nullptr, *r = nullptr;
	node(int _s, int _e) {
		s=_s, e=_e, m =(s+e)/2;
		val=0, lazy=0;
	}
	
	void create() {
		if (s!=e) {
			l = new node(s,m);
			r = new node(m+1,e);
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
		val+=v;
		lazy+=v;
	}

	int query(int x, int y) {
		prop();
		if (x<=s && y>=e) return val;
		if (y<=m) return l->query(x,y);
		if (x>=m+1) return r->query(x,y);
		return max(l->query(x,y),r->query(x,y));
	}
	
	void update(int x, int y, int v) {
		if (x==s&&y==e) {
			push(v);
			return;
		}
		
		prop();
		if (y<=m) l->update(x,y,v);
		else if (x>m) r->update(x,y,v);
		else {
			l->update(x,m,v);
			r->update(m+1,y,v);
		}
		val=max(l->val,r->val);
	}
} *root;

signed main() {
	ios::sync_with_stdio(0);
	cin.tie(nullptr);
	int n,m; cin>>n>>m;
	vector<pii> ranges(n);
	root = new node(0,1e6);
	for(int i=0;i<n;i++) {
		int l,r; cin>>l>>r;
		ranges[i]={l,r};
	}
	
	vector<int> temp; 
	for(int i=0;i<n;i++) {
		temp.push_back(ranges[i].first);
		temp.push_back(ranges[i].second);
	}
	
	sort(temp.begin(),temp.end());
	unordered_map<int,int> disc;
	for(int i=0;i<2*n;i++){
		disc[temp[i]]=lower_bound(temp.begin(),temp.end(), temp[i])-temp.begin();
	}
	
	//for(pii x: disc) cout<<x.first<<" "<<x.second<<"\n";
	sort(ranges.begin(),ranges.end(),cmp);
	//cout<<"sorted: ";
	//for(int i=0;i<n;i++) cout<<ranges[i].first<<" "<<ranges[i].second<<"\n";
	//cout<<"\n";
	int l=0,r=0;
	int ans=INT_MAX;
	while(l<n&&r<n) {
		//cout<<l<<" "<<r<<"\n";
		int mx = root->query(0,1e6);
		//cout<<mx<<"\n";
		if(mx>=m) {
			ans=min(ans,(ranges[r].second-ranges[r].first)-(ranges[l].second-ranges[l].first));
			//cout<<"discretised l range: "<<disc[ranges[l].first]<<" "<<disc[ranges[l].second]<<"\n";
			//cout<<"discretised r range: "<<disc[ranges[r].first]<<" "<<disc[ranges[r].second]<<"\n";
			
			root->update(disc[ranges[l].first],disc[ranges[l].second],-1);
			l++;
		}
		else {
			r++;
			if(r<=n-1)root->update(disc[ranges[r].first],disc[ranges[r].second],1);
		}
	}
	
	if(ans==INT_MAX) cout<<-1;
	else cout<<ans;
	return 0;
}
