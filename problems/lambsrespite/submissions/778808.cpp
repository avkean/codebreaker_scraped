/*
 Problem log:
	I got my brain fried doing ts so u don't have to worry if u can't do it/
	extremely gay min prefixsum on segtree. Fking Kadane's algorithm application btw.
 */
//#pragma GCC optimize("O3,unroll-loops")
//#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#include <bits/stdc++.h>
#define ll long long
#define vll vector<ll>
#define pll pair<ll,ll>  
#define fir first
#define sec second
#define pushf push_front
#define pushb push_back
#define popf pop_front
#define popb pop_back
#define mp make_pair
#define all(a) a.begin(), a.end()
#define f(a) for(ll _ = 0; _<a; _++)   
#define fa(i,a) for(ll i = 0; i<a; i++)
#define fab(i,a,b) for(ll i = a; i<b; i++)
#define rf(a) for (ll _ = (a)-1; _ >= 0; --_)
#define rfa(i, a) for (ll i = (a)-1; i >= 0; --i)
#define rfab(i, a, b) for (ll i = (b)-1; i >= a; --i)
#define inf LLONG_MAX/2
#define ninf LLONG_MIN/2  
#define input(a,b) a b;cin>>b
using namespace std;
struct lamb{
	ll tot, lsum, rsum, msum;
};
lamb merge(lamb a, lamb b){
		lamb res;
		res.tot = a.tot + b.tot;
		res.lsum = min(a.lsum, a.tot + b.lsum);
		res.rsum = min(a.rsum + b.tot, b.rsum);
		res.msum = min(a.rsum + b.lsum, min(a.msum, b.msum));
		return res;
}
struct node{
	lamb val;
	ll s, e;
	node *left, *right;
	node(ll s, ll e):s(s), e(e){
		val = {0,0,0,0};
		if(s!=e){
			ll mid = (s+e)/2;
			left = new node(s, mid);
			right = new node(mid+1, e);
		}	
	}
	
	void update(ll k, ll v){
		if(s==e){
			val = {v, min(0ll, v), min(0ll, v), min(0ll, v)};
			return;
		}
		ll mid = (s+e)/2;
		if(k<=mid) left->update(k,v);
		else right->update(k,v);
		val = merge(left->val, right->val);
	}
	lamb query(ll l, ll r){
		if(r<s||l>e) return {0,0,0,0};
		if(l<=s&&e<=r) return val;
		return merge(left->query(l,r), right->query(l,r));
	}
}*st;

int main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	input(ll, n);
	input(ll, q);
	st = new node(0, n-1);
	fa(i, n){
		input(ll, a);
		st->update(i, a);
	}
	f(q){
		input(ll, t);
		if(t==1){
			ll l, r, x;
			cin>>l>>r>>x;
			--l; --r;
			ll respite = (x+9)/10;
			ll ans = x;
			if(l!=0){
				lamb temp = st->query(0,l-1);
				if(x+temp.msum<=0){
					cout<<0<<"\n";
					continue;
				}
				ans += temp.rsum;
			}
			lamb temp = merge({ans-x, ans-x, ans-x, ans-x}, st->query(l,r));
			if(x+temp.msum<=respite){
				ans = respite;
			}else{
				ans = x + temp.rsum;
			}
			if(r!=n-1){
				lamb last = merge({ans-x, ans-x, ans-x, ans-x}, st->query(r+1, n-1));
				if(x+last.msum<=0){
					cout<<0<<"\n";
					continue;
				}
				ans = x + last.rsum;
			}
			cout<<ans<<"\n";
		}else{
			ll i, x;
			cin>>i>>x;
			i--;
			st->update(i,x);
		}
		
	}
	return 0;
}
                                                              
