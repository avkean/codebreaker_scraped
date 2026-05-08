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
//using namespace __gnu_pbds;
//#define ordered_set tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>
//#define ordered_multiset tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update>
typedef long long ll;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<ll, pi> pii;
typedef pair<pi, pi> piii;
ll n, m, q;

// Persistent Segment Tree (RURQ)
struct node{

    int s, e, m; 
    ll val; 
    ll lazy; 
    node *l, *r; 
	node (int S, int E)
	{ 
       s = S, e = E, m = (s+e)/2;
       val = 0; 
       lazy = 0; 
       l=r=nullptr;
 
    }
	void create(){createl(); creater();}
    void createl()  {if(s != e && l==nullptr) l = new node(s, m); }
    void creater()  {if(s != e && r==nullptr) r = new node(m+1, e); }
    node * copy()
    {
		node * ret = new node(s,e);
		ret->l = l;
		ret->r = r;
		ret->val = val;
		ret->lazy = lazy;
		return ret;
	}
	
	node * update(int S, int E, ll V)
	{ 
       if(s==S && e==E) 
       {
		   node * ret = copy();
		   ret->lazy += V; 
		   return ret;
	   }
	   create();
	   node * ret = copy();
       if(E <= m) 
       {
		   ret->l = l->update(S, E, V);
		   ret->val = max(ret->l->val + ret->l->lazy, ret->r->val + ret->r-> lazy);
	   }
       else if (m < S)
       {
		    ret->r = r->update(S, E, V); 
		    ret->val = max(ret->l->val + ret->l->lazy, ret->r->val + ret->r-> lazy);
	   }
       else 
       {
		   ret->l = l->update(S, m, V);
		   ret->r = r->update(m+1, E, V); 
		   ret->val = max(ret->l->val + ret->l->lazy, ret->r->val + ret->r-> lazy);
       }
       return ret;
    }
	ll query(int S, int E)
	{
       if(s == S && e == E) return val + lazy; 
       if(E <= m) return ((l==nullptr)?0:l->query(S, E)) + lazy; 
       else if(S >= m+1) return ((r==nullptr)?0:r->query(S, E)) + lazy; 
       else return max(((l==nullptr)?0:l->query(S, m)), ((r==nullptr)?0:r->query(m+1, E))) + lazy; 
	}

} *root[100005];
 


void init(int L, int M, int Q)
{
	n = L, m = M, q = Q;
	root[0] = new node(0, n-1);
}
void proposal(int N, int K, int A, int B, int C)
{
	//show2(N, K);
	//show3(A,B,C);
	root[N] = root[K]->update(A, B, C);
}
long long max_height(int P, int X, int Y)
{
	return root[P]-> query(X, Y);
}
