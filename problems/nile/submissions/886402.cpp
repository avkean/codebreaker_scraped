// painful debugging

#include "nile.h"
#include <bits/stdc++.h>
#define int long long
using namespace std;
typedef long long ll;

struct dsu {
	vector<int> par;
	vector<int> sz;
	vector<int> l,r;

	void init(int v) {
		par.resize(v);
		sz.resize(v);
		l.resize(v);
		r.resize(v);
		for (int i=0;i<v;i++) par[i]=i;
		for (int i=0;i<v;i++) sz[i]=1;
		for(int i=0;i<v;i++) l[i]=i;
		for(int i=0;i<v;i++) r[i]=i; 
	}

	int root(int v) {
		if (par[v]==v) return v;
		else return par[v] = root(par[v]);
	}

	void merge(int u, int v) {
		int pu = root(u);
		int pv = root(v);
		if(pu==pv)return;
		if(l[pu]>r[pv])swap(pu,pv);
		if (sz[pu]>=sz[pv]) {
			par[pv]=pu;
			sz[pu]+=sz[pv];
			r[pu]=r[pv];
		}
		else {
			par[pu]=pv;
			sz[pv]+=sz[pu];
			l[pv]=l[pu];
		}
	}

	bool sameSet(int u, int v) {
		return root(u) == root(v);
	}
};


struct node {
	int s,e,m;
	ll odd_val,even_val;
	node *l,*r;
	node(int _s, int _e) {
		s=_s,e=_e,m=(s+e)/2;
		odd_val=LLONG_MAX; even_val=LLONG_MAX;
		if(s!=e){
			l=new node(s,m);
			r=new node(m+1,e);
		}
	}
	
	void update(int x, ll v) {
		if(s==e) {
			odd_val=v;
			even_val=LLONG_MAX;
			return;
		}
		if(x<=m)l->update(x,v);
		else r->update(x,v);
		if((l->e - l->s + 1)%2==0) {
			odd_val = min(l->odd_val,r->odd_val);
			even_val = min(l->even_val,r->even_val);
		}
		else {
			odd_val = min(l->odd_val,r->even_val);
			even_val = min(l->even_val,r->odd_val);
		}
	}
	
	pair<ll,ll> qry(int x, int y) {
		if(s==x&&e==y)return {odd_val, even_val};
		else if(y<=m)return l->qry(x,y);
		else if(x>m)return r->qry(x,y);
		else {
			pair<ll,ll> lres = l->qry(x,m);
			pair<ll,ll> rres = r->qry(m+1,y);
			ll ov,ev;
			if((m-x+1)%2==0) {
				ov = min(lres.first,rres.first);
				ev = min(lres.second,rres.second);
			}
			else {
				ov = min(lres.first,rres.second);
				ev = min(lres.second,rres.first);
			}
			return {ov,ev};
		}
	}
}*root;

struct node2 {
	int s,e,m;
	ll val;
	node2 *l,*r;
	node2(int _s, int _e) {
		s=_s,e=_e,m=(s+e)/2;
		val=LLONG_MAX;
		if(s!=e){
			l=new node2(s,m);
			r=new node2(m+1,e);
		}
	}
	
	void update(int x, ll v) {
		if(s==e) {
			val=v;
			return;
		}
		if(x<=m)l->update(x,v);
		else r->update(x,v);
		val=min(l->val,r->val);
	}
	
	ll qry(int x, int y) {
		if(s==x&&e==y)return val;
		else if(y<=m)return l->qry(x,y);
		else if(x>m)return r->qry(x,y);
		else return min(l->qry(x,m),r->qry(m+1,y));
	}
}*root2;

std::vector<long long> calculate_costs(std::vector<signed> W, std::vector<signed> A,
                                       std::vector<signed> B, std::vector<signed> E) {
	int n = W.size();
	int Q = (int)E.size();
	vector<ll> res(Q, 0);
	vector<pair<int,int>> queries;
	vector<pair<ll,pair<ll,ll>>> items;
	
	for(int i=0;i<Q;i++) queries.push_back({E[i],i});
	sort(queries.begin(),queries.end());
	for(int i=0;i<n;i++) {
		items.push_back({W[i], {A[i], B[i]}});
	}
	
	sort(items.begin(), items.end());
	for(int i=0;i<n;i++) {
		W[i]=items[i].first, A[i]=items[i].second.first, B[i]=items[i].second.second;
	}
	
	// critical points: weight difference of each gap, queries, node activations (at the point where d = max(w[i]-w[i-1],w[i+1]-w[i]))
	// for groups of even size, take everything
	// for groups of odd size, choose the smallest gain to exclude (either odd position items or activated items)
	
	priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> diffs;
	priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> nodes;
	for(int i=0;i<n-1;i++) {
		diffs.push({W[i+1]-W[i],i});
	}
	//nodes.push({0,0});
	//nodes.push({0,n-1});
	for(int i=1;i<n-1;i++) {
		nodes.push({W[i+1]-W[i-1],i});
	}
	
	root = new node(0,n-1);
	root2 = new node2(0,n-1);
	dsu* d = new dsu();
	d->init(n);
	
	int tot=0;
	for(int i=0;i<n;i++) {
		tot+=B[i];
	}
	
	vector<ll> gain(n);
	for(int i=0;i<n;i++) {
		root->update(i,A[i]-B[i]);
		gain[i]=A[i]-B[i];
	}
	int excl=0;
	for(int i=0;i<n;i++) excl+=gain[i];
	
	for(auto query: queries) {
		int x = query.first, id = query.second;
		//cout<<"start handling query with value: "<<x<<"\n";
		while(!diffs.empty() && diffs.top().first <= x) {
			pair<int,int> diff = diffs.top();
			diffs.pop();
			//cout<<"merge operation for index: "<<diff.second<<"\n";
			int l1 = d->l[d->root(diff.second)];
			int r1 = d->r[d->root(diff.second)];
			int l2 = d->l[d->root(diff.second + 1)];
			int r2 = d->r[d->root(diff.second + 1)];
			d->merge(diff.second, diff.second+1);
			int l3 = d->l[d->root(diff.second)];
			int r3 = d->r[d->root(diff.second)];
			
			//cout<<"left segment: "<<l1<<" "<<r1<<"\n";
			//cout<<"right segment: "<<l2<<" "<<r2<<"\n";
			//cout<<"merged segment: "<<l3<<" "<<r3<<"\n";

			ll a1 = root2->qry(l1,r1);
			//cout<<"root2 query "<<l1<<" "<<r1<<" result: "<<a1<<"\n";
			//if(a1==LLONG_MAX)a1=0;
			ll a2 = root2->qry(l2,r2);
			//cout<<"root2 query "<<l2<<" "<<r2<<" result: "<<a2<<"\n";
			//if(a2==LLONG_MAX)a2=0;
			ll a3 = root2->qry(l3,r3);
			//cout<<"root2 query "<<l3<<" "<<r3<<" result: "<<a3<<"\n";
			//if(a3==LLONG_MAX)a3=0;
			if((r1-l1+1)%2!=0) excl -= min(min(root->qry(l1,r1).first,(ll)a1),(ll)gain[r1]);
			if((r2-l2+1)%2!=0) excl -= min(min(root->qry(l2,r2).first,(ll)a2),(ll)gain[r2]);
			//cout<<"excl after remove: "<<excl<<"\n";
			if((r3-l3+1)%2!=0) excl += min(min(root->qry(l3,r3).first, (ll)a3), (ll)gain[r3]);
			//cout<<"excl after merge: "<<excl<<"\n";
		}
		
		while(!nodes.empty() && nodes.top().first <= x) {
			pair<int,int> y = nodes.top();
			nodes.pop();
			//cout<<"activate node index: "<<y.second<<"\n";
			int l = d->l[d->root(y.second)];
			int r = d->r[d->root(y.second)];
			ll a1 = root2->qry(l,r);
			//cout<<"root2 query "<<l<<" "<<r<<" result: "<<a1<<"\n";
			//if(a1==LLONG_MAX)a1=0;
			if((r-l+1)%2!=0) excl -= min(min(root->qry(l,r).first, (ll)a1),(ll)gain[r]);
			root2->update(y.second, gain[y.second]);
			ll a2 = root2->qry(l,r);
			//cout<<"root2 query "<<l<<" "<<r<<" result: "<<a2<<"\n";
			//if(a2==LLONG_MAX)a2=0;
			if((r-l+1)%2!=0) excl += min(min(root->qry(l,r).first, (ll)a2),(ll)gain[r]);
		}
		//cout<<"excluded value: "<<excl<<"\n";
		res[id]=tot+excl;
	}
	
	return res;
}