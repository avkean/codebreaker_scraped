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
struct node { ll val[60]; ll s, e; node *left, *right; node (ll s, ll e):s(s),e(e){ if(s==e){ fa(i,60) val[i] = 0; return; } ll mid = (s+e)/2; left = new node(s, mid); right = new node(mid+1, e); fa(i,60) val[i] = 0; } void update(ll k, ll v){ if(s==e){ fa(i,60){ if(i%v==0) val[i] = 2; else val[i] = 1; } return; } ll mid = (s+e)/2; if(k<=mid) left->update(k,v); else right->update(k,v); fa(i,60){ val[i] = left->val[i] + right->val[(i+left->val[i])%60]; } } pll query(ll l, ll r, ll z){ if (r < s || e < l) return {0,z}; if (l <= s && e <= r) return {val[z],z+val[z]}; ll sum = 0; pll temp = left->query(l,r,z); sum+=temp.first; pll temp2 = right->query(l,r,temp.second%60); sum+= temp2.first; return {sum, temp2.second%60}; } }*st; 
int main(){ ios_base::sync_with_stdio(0); cin.tie(0); input(ll, n); input(ll, q); st = new node(0,n-1); fa(i,n){ input(ll, a); st->update(i, a); } f(q){ input(ll,t); if(t==0){ input(ll, l); input(ll, r); pll res = st->query(l,r-1,0); cout<<res.first<<"\n"; }else{ input(ll, k); input(ll, v); st->update(k,v); } } return 0; }