#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 1e6+5;
const ll maxq = 3e5+5;

struct segtree_val{
    ll s,e,val,lazy,cnt;
};
struct segtree{
	ll s, e, m;
	segtree_val cur = segtree_val({0,0,0,0,0});
	segtree *l = nullptr, *r = nullptr;
	
	segtree(ll ss, ll ee){
		s = ss, e = ee;
		m = (s+e)/2;
        cur.s = s;
        cur.e = e;
		cur.cnt =1;
		if(s!=e){
			createChildren();
			cur = merge(l->cur,r->cur);
		}
	}
	
	void createChildren(){
		if (l == nullptr && s != e){
			l = new segtree(s, m);
			r = new segtree(m+1, e);
		}
	}
	
	void prop(){
		if (s != e){
			l->cur.lazy += cur.lazy;
			r->cur.lazy += cur.lazy;
		}
		cur.val += cur.lazy;
		cur.lazy = 0;
	}

    segtree_val merge(const segtree_val l1,const segtree_val r1){
		segtree_val res({s,e,min(l1.val,r1.val),0,0});
		if(l1.val==res.val) res.cnt += l1.cnt;
		if(r1.val==res.val) res.cnt += r1.cnt;
		return res;
    }
	
	//range add
	void update(ll qs, ll qe, ll k){
		prop();
		if (qs <= s && e <= qe){
			cur.lazy += k;
			prop();
			return;
		}
		
		if (qe <= m){
			l->update(qs, qe, k);
		}
		else if (qs > m){
			r->update(qs, qe, k);
		}
		else{
			l->update(qs, m, k);
			r->update(m+1, qe, k);
		}
		
		l->prop(); r->prop();
        cur = merge(l->cur,r->cur);
		return;
	}
} *groot;

ll N,Q;
ll a[maxn];
int main(){
	scanf("%lld%lld",&N,&Q);
	for(int i=1;i<=N;i++) scanf("%lld",&a[i]);

	groot = new segtree(1,N);

	for(ll i=1;i<=N;i++){
		groot->update(i,i,-i*(i+1)/2);
		groot->update(i,N,a[i]);
	}

	printf("%lld\n",groot->cur.cnt);
	for(ll i=1;i<Q;i++){
		ll l,r;scanf("%lld%lld",&l,&r);
		groot->update(l,N,a[r]-a[l]);
		groot->update(r,N,a[l]-a[r]);
		swap(a[l],a[r]);
		printf("%lld\n",groot->cur.cnt);
	}
}