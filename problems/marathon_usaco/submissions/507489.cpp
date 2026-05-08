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

ll x[100005], y[100005], l, xx, yy;



struct node {
    int s, e, m; 
    ll sum, dif;
    node * l, * r; 
    node(int S, int E) { 
        s = S, e = E, m = (s + e) / 2;
        sum = dif=  0;
        if (s != e) { 
            l = new node(s, m); 
            r = new node(m + 1, e); 
        }
    }
    void update1(int X, int V) { 
        if (s == e) sum = V;
        else { 
            if (X <= m) l -> update1(X, V); 
            else r -> update1(X, V); 
            sum = l -> sum + r -> sum; 
        }
    }
    
    void update2(int X, int V) { 
        if (s == e) dif = V;
        else { 
            if (X <= m) l -> update2(X, V); 
            else r -> update2(X, V); 
			dif = min(l -> dif, r ->dif);
        }
    }
    ll query1(int S, int E) {
		if (s > E) return 0;
        else if (s == S && e == E) return sum;
        else if (E <= m) return l -> query1(S, E);
        else if (S >= m + 1) return r -> query1(S, E);
        else return l -> query1(S, m) + r -> query1(m + 1, E);
    }
    ll query2(int S, int E) {
		if (s > E) return 0;
        else if (s == S && e == E) return dif;
        else if (E <= m) return l -> query2(S, E);
        else if (S >= m + 1) return r -> query2(S, E);
        else return min(l -> query2(S, m), r -> query2(m + 1, E));
    }
}* root;


void updatesum(ll i)
{
	root->update1(i, abs(x[i+1]-x[i]) + abs(y[i+1]-y[i]));
}

void updatedif(ll i)
{
	root->update2(i, abs(x[i+1] - x[i-1]) + abs(y[i+1] - y[i-1]) - abs(x[i]-x[i-1]) - abs(x[i+1] - x[i]) - abs(y[i]-y[i-1]) - abs(y[i+1] - y[i]));
}
	 




int main()
{
	ll n, q;
	input2(n,q);
	for (ll i=1; i<=n; ++i) {input2(x[i], y[i]);}
	root = new node(1, n);
	for (ll i=1; i<=n-1; ++i) updatesum(i);
	for (ll i=2; i<=n-1; ++i) updatedif(i);
	while (q--)
	{
		char t;
		cin >> t;
		if (t=='U')
		{
			input3(l, xx, yy);
			x[l] = xx, y[l] = yy;
			for (ll i=l-1; i<=l; ++i) if (i >=1 && i <= n-1) updatesum(i);
			for (ll i=l-1; i<=l+1; ++i) if (i >=2 && i <= n-1) updatedif(i);
		}
		else
		{
			input2(xx, yy);
			//show2(root->query1(xx, yy-1), root->query2(xx+1, yy - 1));
			ll ans = root->query1(xx, yy-1) + min(0LL, root->query2(xx+1, yy - 1));
			print(ans, '\n');
			
		}
	}
	return 0;
}
