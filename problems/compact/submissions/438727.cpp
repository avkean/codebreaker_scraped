#include <bits/stdc++.h>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/tree_policy.hpp>
//#include "bits_stdc++.h"
#define f first
#define s second
#define pb push_back
#define mp make_pair
#define lb lower_bound
#define ub upper_bound
#define input(x) scanf("%lld", &x);
#define input2(x, y) scanf("%lld%lld", &x, &y);
#define input3(x, y, z) scanf("%lld%lld%lld", &x, &y, &z);
#define input4(x, y, z, a) scanf("%lld%lld%lld%lld", &x, &y, &z, &a);
#define print(x, y) printf("%lld%c", x, y);
#define show(x) cerr << #x << " is " << x << endl;
#define show2(x,y) cerr << #x << " is " << x << " " << #y << " is " << y << endl;
#define show3(x,y,z) cerr << #x << " is " << x << " " << #y << " is " << y << " " << #z << " is " << z << endl;
#define discretize(x) sort(x.begin(), x.end()); x.erase(unique(x.begin(), x.end()), x.end());
using namespace std;
//using namespace __gnu_pbds;
//#define ordered_set tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>
//#define ordered_multiset tree<int, null_type, less_equal<int>, srb_tree_tag, tree_order_statistics_node_update>
typedef long long ll;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<ll, pi> piii;
typedef pair<pi, pi> pii;
ll const INF  = 1e9;
struct node {
    ll s, e, m; 
    ll val; 
    node * l, * r; 
    node(int S, int E) { 
        s = S, e = E, m = (s + e) / 2;
        val = 0;
        if (s != e) { 
            l = new node(s, m); 
            r = new node(m + 1, e); 
        }
    }
    void update(ll X, ll V) { 
        if (s == e) val = V;
        else { 
            if (X <= m) l -> update(X, V); 
            else r -> update(X, V); 
            val = min(l -> val, r -> val); 
        }
    }
    ll query(ll S, ll E) {
        if (s == S && e == E) return val;
        else if (E <= m) return l -> query(S, E);
        else if (S >= m + 1) return r -> query(S, E);
        else return min(l -> query(S, m), r -> query(m + 1, E));
    }
    
}* root;



int main()
{
	ll n, small, d, dp;
	input3(n, small, d);
	ll arr[n+5];
	multiset<ll> s;
	root = new node(0, n+1);
	ll l = 1;
	ll dif = -1;
	for (ll i=1; i<=n; ++i) input(arr[i]);
	for (ll r=1; r<=n; ++r)
	{
		//show(r);
		s.insert(arr[r]);
		dif = *(--s.end()) - *s.begin();
		//show(dif);
		while (dif>d)
		{
			s.erase(s.lb(arr[l]));
			dif = *(--s.end()) - *s.begin();
			//show(dif);
			l++;
		}
		//show(l);
		ll upper = r-small+1;
		dp = INF;
		if (l<=upper) dp = root->query(l, upper)+1;
		root->update(r+1, dp);
		//show(dp);
		
	}
	if (dp<INF) {print(dp, '\n');}
	else {print(-1LL, '\n');}
	
	return 0;
}

