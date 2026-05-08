#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 1e6+5;
struct node{
	node *l = nullptr, *r = nullptr;
	ll s, e, m;
	ll val, lazy; 
	node(ll _s, ll _e){
		s = _s;
		e = _e;
		
		m = (s+e)/2;
		lazy = 0;
		val = 0;
        if (s != e){
			if (l == nullptr){
				l = new node(s, m);
				r = new node(m+1, e);
			}
		}
	}
	
	void prop(){
		val += lazy;
		if (s != e){
			l->lazy += lazy;
			r->lazy += lazy;
		}
		lazy = 0;
	}
	
	ll query(ll qs, ll qe){
		prop();
		if (qs <= s && e <= qe){
			return val;
		}
		
		if (qe <= m){
			return l->query(qs, qe);
		}
		if (qs > m){
			return r->query(qs, qe);
		}
		
		return min(l->query(qs, m),r->query(m+1, qe));
	}

	void update(ll qs, ll qe, ll k){
		prop();
		if (qs <= s && e <= qe){
			lazy += k;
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
		val = min(l->val,r->val);
	}
};


ll N,M,C,a[maxn],b[maxn];
ll x[maxn];
ll ans = 0;
ll t[maxn];
ll idx[maxn];
priority_queue<ll> unbound;

int main(){
    scanf("%lld%lld%lld",&N,&M,&C);
    for(int i=0;i<N;i++) scanf("%lld",&a[i]);
    for(int i=0;i<N;i++) scanf("%lld",&b[i]);
    for(int i=0;i<N;i++) ans += a[i];

    node T(0,N-1);

    //first layer
    for(ll i=0,cur=M;i<N;i++){
        t[i] = cur;
        cur += a[i]/C;
    }
    for(ll i=N-1,suff=LLONG_MAX;i>=0;i--){
        ll tmp = min(a[i]%C,min(min(b[i],t[i]),suff));
        x[i] += tmp;
        suff = min(suff,t[i])-tmp;
    }

    //second layer
    for(ll i=0,cur=M;i<N;i++){
        cur -= x[i];
        t[i] = cur;
        cur += (a[i]-x[i])/C;
    }
    for(ll i=N-1,suff=LLONG_MAX;i>=0;i--){
        ll tmpc = min(min(b[i]-x[i],t[i])/C,suff/(C+1));
        x[i] += tmpc*C;
        suff = min(suff-tmpc*(C+1),t[i]-tmpc*C);
    }

    //third layer
    for(ll i=0,cur=M;i<N;i++){
        cur -= x[i];
        t[i] = cur;
        T.update(i,i,t[i]);
        cur += (a[i]-x[i])/C;
    }
    iota(idx,idx+N,0);sort(idx,idx+N,[](ll u,ll v){
        if(b[u]-x[u]!=b[v]-x[v]) return b[u]-x[u] > b[v]-x[v];
        return u > v;
    });
    for(int z=0;z<N;z++){
        ll i = idx[z];
		unbound.push(i);
        while(!unbound.empty()){
            ll cur = unbound.top();
            ll tmp = min({T.query(cur,cur), (cur+1<N ? T.query(cur+1,N-1)-1:ll(1e9+1)), b[i]-x[i]});
            if(tmp <= (z==N-1? 0 : b[idx[z+1]]-x[idx[z+1]]) ) break;
            unbound.pop();

            x[cur] += tmp;
            T.update(cur,cur,-tmp);
            if(cur+1<N) T.update(cur+1,N-1,-tmp-1);
        }
    }

    for(int i=0;i<N;i++) ans -= x[i];
    printf("%lld\n",ans);
}