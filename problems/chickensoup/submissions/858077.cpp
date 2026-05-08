#include <bits/stdc++.h>
#define int long long
using namespace std;
typedef pair<int,int> pii;

const int mod = 998244353;
struct node {
	int s,e,m;
	vector<int> v;
	node *l,*r;
	node(int _s, int _e) {
		s=_s,e=_e,m=(s+e)/2;
		v = {0,0,0};
		if(s!=e){
			l=new node(s,m);
			r=new node(m+1,e);
		}
	}
	
	void update(int x, int y) {
		if(s==e) {
			y%=mod;
			v = {y,y,y};
			return;
		}
		if(x<=m)l->update(x,y);
		else r->update(x,y);
		v = merge(l->v,r->v,(r->e - r->s + 1));
	}
	
	vector<int> qry(int x, int y) {
		if(s==x&&e==y)return v;
		else if(y<=m)return l->qry(x,y);
		else if(x>m)return r->qry(x,y);
		vector<int> res = merge(l->qry(x,m),r->qry(m+1,y),y-m);
		//cout<<"ans for range "<<x<<" "<<y<<"\n";
		//cout<<res[0]<<" "<<res[1]<<" "<<res[2]<<"\n";
		return res;
	}
	
	vector<int> merge(vector<int> a, vector<int> b, int r_size) {
		vector<int> res(3);
		res[0] = (a[0] + b[0]) % mod;
		res[1] = ((a[1] + b[1]) % mod + r_size * a[0]) % mod;
		res[2] = ((a[2] + b[2]) % mod + r_size * a[1] % mod + 
			(r_size * (r_size+1) / 2 % mod) * a[0] % mod) % mod;
		return res;
	}
}*root;

signed main() {
	ios::sync_with_stdio(0);
	cin.tie(nullptr);
	int n,q; cin>>n>>q;
	root = new node(0,n-1);
	for(int i=0;i<n;i++) {
		int x; cin>>x;
		root->update(i,x);
	}
	for(int i=0;i<q;i++) {
		int t; cin>>t;
		if(t==1) {
			int x,v; cin>>x>>v; x--;
			root->update(x,v);
		}
		else {
			int x; cin>>x; x--;
			cout<<((root->qry(0,x))[2])%mod<<"\n";
		}
	}
	return 0;
}