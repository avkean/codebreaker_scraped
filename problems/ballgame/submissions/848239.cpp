#include "ballgame.h"
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct node{
	ll s,e;
	node *l, *r;
	ll add_val;
	ll sum;
	node(ll _s, ll _e): s(_s), e(_e), l(NULL), r(NULL), add_val(0), sum(0){
		return;
	}
	void create_children(){
		if (s==e) return;
		if (l != NULL) return;
		ll m = (s+e)>>1;
		l = new node(s,m);
		r = new node(m+1,e);
	}
	void combine(){
		if (l == NULL) return;
		sum = l->sum + r->sum;
	}
	void self_add(ll v){
		sum += v;
		add_val += v;
	}
	void lazy_propagate(){
		if (s==e) return;
		if (add_val != 0){
			l->self_add(add_val), r->self_add(add_val);
			add_val = 0;
		}
	}
	void add(ll x, ll y, ll v){
		if (s==x && e==y) {self_add(v); return;}
		ll m = (s+e)>>1;
		create_children(); lazy_propagate();
		if (x<=m) l->add(x,min(m,y),v);
		if (y>m) r->add(max(x,m+1),y,v);
		combine();
	}
	ll range_sum(ll x, ll y){
		if (s==x && e==y) return sum;
		if (l==NULL) return sum / (e-s+1)*(y-x+1);
		ll m = (s+e)>>1;
		lazy_propagate();
		if (y<=m) return l->range_sum(x,y);
		if (x>m) return r->range_sum(x,y);
		return  l->range_sum(x,m) + r->range_sum(m+1,y);
	}
	~node(){
		if (l != NULL) delete l;
		if (r != NULL) delete r;
	}
} *root;

int ballgame(int N, int L, int D, int H[], int C[]) {
	root = new node(0,N-1);
	vector<pair<ll,ll>> guy,guy2;
	for (int i=0;i<N;i++) guy2.push_back({C[i],H[i]});
	sort(guy2.begin(),guy2.end());
	for (int i=0;i<N;i++) guy.push_back({guy2[i].second,i});
	sort(guy.begin(),guy.end(),greater<>());
	ll right[N],left[N];
	ll idx = 0;
	for (int i=0;i<N;i++){
		while (guy2[idx].first + D < guy2[i].first) idx++;
		left[i] = idx;
	}
	idx = N-1;
	for (int i=N-1;i>=0;i--){
		while (guy2[idx].first - D > guy2[i].first) idx--;
		right[i] = idx;
	}
	root->add(guy[0].second,guy[0].second,1);
	ll mod = 1e9+7;
	for (int i=1;i<N;i++){
		root->add(guy[i].second,guy[i].second,root->range_sum(left[guy[i].second],right[guy[i].second])%mod);
		//cout << guy[i].second << ' ' << left[guy[i].second] << ' ' << right[guy[i].second] << ' ' << root->range_sum(guy[i].second,guy[i].second)%mod << "\n";
	}
	return root->range_sum(guy[N-1].second,guy[N-1].second)%mod;
}
