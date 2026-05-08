#include <bits/stdc++.h>

using namespace std;

#define int long long
#define pb push_back
#define elif else if
#define haruka ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);
#define pqa priority_queue<int, vector<int>,greater<int> >
#define f(i,n) for(int i = 0; i < n;i++)
#define endl "\n"
#define sz(x) ((int)x.size())
#define all(v) (v).begin(),(v).end()
#define pi pair<int,int>

int d[200008];

struct node{
	node *l = nullptr, *r = nullptr;
	int s,e,m;
	
	pair<int,int> val;
	
	node(int _s, int _e){
		s = _s;
		e = _e;
		m = (s+e)/2;
		if(s == e){
			val = {d[s],s};
		}else{
			l = new node(s,m);
			r = new node(m+1,e);
			pi lq = l->val;
			pi rq = r->val;
			if(lq.first == rq.first){
				val = min(lq,rq);
			}else{
				val =  max(lq,rq);
			}
		}
	}
	
	pair<int,int> query(int qs, int qe){
		if(qs <= s && e <= qe){
			return val;
		}
		if(qe <= m){
			return l->query(qs,qe);
		}
		if(qs > m){
			return r->query(qs,qe);
		}
		pi lq = l->query(qs,qe);
		pi rq = r->query(qs,qe);
		if(lq.first == rq.first){
			return min(lq,rq);
		}else{
			return max(lq,rq);
		}
	}
	
	void update(int x, int v){
		if(s == e){
			val.first = v;
			return;
		}
		if(x <= m){
			l->update(x,v);
		}else{
			r->update(x,v);
		}
		
		pi lq = l->val;
		pi rq = r->val;
		if(lq.first == rq.first){
			val =  min(lq,rq);
		}else{
			val = max(lq,rq);
		}
	}
};

void solve(){
	int n,m;cin>>n>>m;
	f(i,n){
		cin>>d[i];
	}
	node stree(0,n-1);
	
	f(i,m){
		int a,b;cin>>a>>b;
		pi res = stree.query(a,b);
		cout << res.first << endl;
		stree.update(res.second, -1);
	}
}
signed main(){
	haruka;
	solve();
}