#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pb push_back
#define fi first
#define se second
#define dd(x) cout<<#x<<" is "<<x<<endl;
#define dd2(x,y) cout<<#x<<" is "<<x<<" "<<#y<<" is "<<y<<endl;
typedef pair<int,int> pii;

vector<int> v;
int d(int x){
	return lower_bound(v.begin(), v.end(), x) - v.begin();
}

struct node{
	int s,e,m,val=0,sum=0;
	node *l = nullptr, *r = nullptr;
	
	node(int S, int E){
		s = S, e = E, m = (s+e)/2;
		if(s != e){
			l = new node(s,m);
			r = new node(m+1,e);
		}
	}
	
	void update(int x, int v){
		if(s == e){
			sum += v;
			val += (v>0)? 1 : -1;
		} else{
			if(x<=m) l->update(x,v);
			else r->update(x,v);
			
			val = l->val + r->val;
			sum = l->sum + r->sum;
		}
	}
	
	int query(int k){
		if(s == e) return k*v[s];
		else if(r->val >= k) return r->query(k);
		else return r->sum + l->query(k - r->val);
	}
}*root;	

signed main(){
	ios::sync_with_stdio(0); cin.tie(0);
	
	int n,c,k; cin>>n>>c>>k;
	int a[n];
	for(int i=0; i<n; i++) cin>>a[i], v.pb(a[i]);
	
	sort(v.begin(), v.end());
	root = new node(0,n);
	
	for(int i=0; i<k+1; i++) root->update(d(a[i]),a[i]);
	
	int ans = root->query(c);
	
	for(int i=k+1; i<n; i++){
		root->update(d(a[i-k-1]), -(a[i-k-1]));
		root->update(d(a[i]), a[i]);
		ans = max(ans, root->query(c));
	}
	
	cout<<ans;
	
	return 0;
}
