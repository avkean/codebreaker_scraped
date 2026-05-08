#include <bits/stdc++.h>

using namespace std;
typedef long long int ll;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
typedef long double ld;
//#define mp make_pair
#define pb push_back
#define vi vector<ll>
#define vii vector<pair<int,int>>
#define ti tuple<ll,ll,ll>
#define tii tuple<ll,ll,ll,ll,ll>
#define pqi priority_queue<ll>
#define dqi deque<int>
#define si set<int>
#define ff first 
#define ss second
#define FOR(i,a,b) for(ll i=(a); i<(b); i++)
#define FORd(i,a,b) for(ll i=(a)-1; i!=(b)-1; i--)
#define all(x) x.begin(),x.end()
#define nl '\n'
#define cma <<','<<
//ll mod = 1e9+7;
ll inf = 1e18;
const ll maxn = 5e5+5;
ll mod = 998244353;

ll l[maxn], r[maxn], a[maxn];
ll p2[maxn], i2[maxn];

ll exp(ll a, ll b){
	if(b == 0) return 1;
	ll cur = a, ans = 1;
	while(b){
		if(b%2==1){
			ans *= cur;
			ans %= mod;
		}
		cur *= cur;
		cur %= mod;
		b /= 2;
	}	
	return ans;
}

ll inv(ll x){
	return exp(x, mod-2);
}

ll fix(ll i){
	i%=mod;
	if (i<0) i+=mod;
	return i;
}

ll fac[maxn];
ll ifac[maxn];

void initfac(){
	fac[0]=1;
	FOR(x,1,maxn) fac[x]=fac[x-1]*x%mod;
	ifac[maxn-1]=inv(fac[maxn-1]);
	FORd(x,maxn,1) ifac[x-1]=ifac[x]*x%mod;
}

ll ncr(ll i, ll j){
	if (i<j) return 0;
	return fac[i]*ifac[j]%mod*ifac[i-j]%mod;
}


int main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0);
	
	initfac();
	p2[0] = 1;
	FOR(i,1,maxn) p2[i] = (2*p2[i-1])%mod;
	i2[maxn-1] = inv(p2[maxn-1]);
	FORd(i,maxn,1) i2[i-1] = i2[i]*2%mod;
	
	int n; cin >> n;
	ll f = n+1;
	ll b = -1;
	FOR(i,1,n+1) cin >> a[i];
	FOR(i,1,n+1){
		l[i] = n+1, r[i] = -1;
	}
	FOR(i,1,n+1){
		if(l[a[i]] != n+1) f = min(f,i);
		l[a[i]] = min(l[a[i]], i);
		r[a[i]] = max(r[a[i]], i);
	}
	for(ll i = n; i>0; i--){
		if(i < r[a[i]]) b = max(b,i);
	}
	vector<pii> v;
	v.pb({0,n+1-b});
	
	FOR(i,1,n+1){
	//	cout << i cma a[i] cma l[a[i]] cma r[a[i]] << nl;
		if(l[a[i]] != i) continue;
		if(l[a[i]] == r[a[i]]) continue;
		if(i >= f) break;
		int sz = v.size();
		if(n+1 - r[a[i]] < v[sz-1].ss) v.pb({l[a[i]], n+1 - r[a[i]]});
	}
	v.pb({f,0});
	
//	for(auto p: v) cout << p.ff cma p.ss << nl;
	
	ll ans = 0;
	int cur = 0;
	FOR(i,0,f+1){
		if(cur+1 < v.size() && i >= v[cur+1].ff) cur++;
		ll p,q;
		tie(p,q) = v[cur];
		if(i != p){
			ll x = i2[q+i]*ncr(q+i-1,i)%mod; //no. of paths with start i, end q x P(that path)
			x = x*(i+q)%mod; //multiply by no. of cards taken
			ans = (ans+x)%mod;
		}else{// i = p
			if(i==0){
				ans = (ans + q*i2[q])%mod;
				continue;
			}
			ll bef = v[cur-1].ss;
			FOR(j, q, bef){
				if(j==q){
					ll x = i2[i+j]*ncr(i+j, i)%mod;
					x = x*(i+j)%mod;
					ans = (ans+x)%mod;
				}else{
					ll x = i2[i+j]*ncr(i+j-1, i-1)%mod; //i-th thing is last to be taken
					x = x*(i+j)%mod;
					ans = (ans+x)%mod;
				}
			}
		} 
	}
	cout << ans;
	
	
	
	
	
	
	
}
/*
1
2
00



*/





