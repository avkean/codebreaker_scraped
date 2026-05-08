#include <bits/stdc++.h>
//#include "bits_stdc++.h"
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/tree_policy.hpp>
#define endl '\n'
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
#define all(x) x.begin(), x.end()
#define discretize(x) sort(x.begin(), x.end()); x.erase(unique(x.begin(), x.end()), x.end());
#define FOR(i, x, n) for (ll i =x; i<=n; ++i) 
#define RFOR(i, x, n) for (ll i =x; i>=n; --i) 
using namespace std;
mt19937_64 rnd(chrono::steady_clock::now().time_since_epoch().count());
//using namespace __gnu_pbds;
//#define ordered_set tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>
//#define ordered_multiset tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update>
typedef long long ll;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<pi, ll> pii;
typedef pair<pi, pi> piii;
ll const INF = 1e18;
ll a[200005];

inline bool samesign(ll x, ll y) {return (x>=0 && y>=0) || (x<=0 && y<=0);}
struct node {
    ll s, e, m; 
    ll le, ri, dp[2][2];
    node * l, * r; 
    node(ll S, ll E) 
    { 
        s = S, e = E, m = (s + e) / 2;
        le = ri = 0;
        dp[0][1] = dp[1][0] = -INF;
        dp[0][0] = dp[1][1] = 0;
        if (s != e) { 
            l = new node(s, m); 
            r = new node(m + 1, e); 
        }
    }
    
    void combine()
    {
		le = l->le, ri  = r->ri;
		for (ll i=0; i<2; ++i)
		{
			for (ll j=0; j<2; ++j)
			{
				dp[i][j] = -INF;
				dp[i][j] = max(max(dp[i][j], l->dp[i][0] + r->dp[1][j]),  max(l->dp[i][1] + r->dp[0][j], l->dp[i][0] + r->dp[0][j]));
				if (samesign(l->ri, r->le )) dp[i][j] = max(dp[i][j], l->dp[i][1] + r->dp[1][j]);
			}
		}
	}
    
    void update(ll X, ll V) 
    { 
        if (s == e) 
        {
			dp[0][0] = 0;
			dp[0][1] = dp[1][0] = -INF;
			dp[1][1] = abs(le + V);
			le += V;
			ri += V;
			
		}
        else 
        { 
            if (X <= m) l -> update(X, V); 
            else r -> update(X, V); 
            combine();
        }
    }
    ll query() {return max(max(dp[0][0], dp[1][0]), max(dp[0][1], dp[1][1]));}

}* root;


int main()
{
	ll n,q, l, r, x;
	input2(n, q);
	root = new node(2, n);
	for (ll i=1; i<=n; ++i) input(a[i]);
	for (ll i=2; i<=n; ++i) {root->update(i, a[i]-a[i-1]);}
	while (q--)
	{
		input3(l, r, x);
		if (l>=2) root->update(l, x);
		if (r+1 <=n) root->update(r+1, -x);
		print(root->query(), '\n');
	}
	
	return 0;
}

