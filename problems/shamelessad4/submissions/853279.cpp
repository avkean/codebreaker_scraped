#include <bits/stdc++.h>
using namespace std;
#define ll long long
const ll mod = 1000000009;
inline ll readInt() {
    ll x = 0;
    char ch = getchar();
    while (ch < '0' || ch > '9') ch = getchar_unlocked();
    while (ch >= '0' && ch <= '9'){
		x = (x << 3) + (x << 1) + ch - '0';
		ch = getchar_unlocked();
	}
    return x;
}
ll bexp(long long a, long long b) {
	if (b == 0)
		return 1;
	long long res = bexp(a%mod, b / 2);
	if (b % 2)
		return (((res * res) % mod) * a)%mod;
	else
		return (res * res)%mod;
}
struct node {
	ll s,e, mid, aval, mval, lazy;
	node *l, *r;
	node(ll s, ll e): s(s), e(e), mid((s+e)>>1), aval(1),mval(1), lazy(1), l(NULL), r(NULL) {
		if(s!=e) {
			l=new node(s,mid);
			r=new node(mid+1,e);
		}
	}
	void prop() {
		if(s != e) {
			l-> lazy *= lazy;
			l-> lazy %= mod;
			r-> lazy *= lazy;
			r-> lazy %= mod;
			l->aval = (l->aval*lazy)%mod;
        	l->mval = (l->mval*bexp(lazy%mod,mid-s+1))%mod;
			r->aval = (r->aval*lazy)%mod;
        	r->mval = (r->mval*bexp(lazy%mod,e-mid))%mod;
		}
		lazy = 1;
	}

	void update(ll S, ll E, ll k) {
        prop();
		if(s == S and e == E) {
			lazy *= k;
			lazy %= mod;
			aval %= mod;
			aval = aval * k;
			aval %= mod;
			mval %= mod;
			mval = (mval * bexp(k, E - S + 1)) % mod;
			return;
		}
        else if(E <= mid) l-> update (S,E,k);
        else if(S > mid) r-> update (S,E,k);
        else l-> update(S, mid, k), r-> update(mid+1, E, k);
		aval = (l->aval%mod + r->aval%mod)%mod;
		mval = (l->mval * r-> mval) % mod;
	}
	ll aq(ll S, ll E){
	    prop();
	    if(s == S and e == E) return aval%mod;
	    if(E <= mid) return l-> aq(S,E)%mod;
	    else if (S>mid) return r-> aq (S,E)%mod;
	    return (l->aq(S,mid)%mod + r->aq(mid+1,E)%mod)%mod;
	}
	ll mq(ll S, ll E){
	   prop();
	   if(s == S and e == E) return mval;
	   if(E <= mid) return l-> mq(S,E);
	   else if (S>mid) return r-> mq(S,E);
	  return (l->mq(S,mid) * r->mq(mid+1,E)) % mod;
	}
} *root;

int main(){
    ll n,q; cin>>n>>q;
    root = new node(0,n);
    for(ll i = 0; i<n; i++){
        root->update(i,i,readInt());
       
    }
    //cout<<"pain"<<"\n";
	// for(int i=0;i<n;i++) cout << root->aq(i, i) << ' ';
	cout << '\n';
    for(ll i = 0; i<q; i++){
        ll type,s,e; cin>>type>>s>>e;
        if(type == 1){
            ll k; cin>>k;
            root->update(s-1,e-1,k);
            //cout<<root->mq(s,s)<<"\n";
        } 
        if(type == 2) {
            cout<<root->aq(s-1,e-1)%1000000009<<"\n";
        }
        if(type == 3) cout<<(root->mq(s-1,e-1)%mod + mod) % mod <<"\n";
    }
}
