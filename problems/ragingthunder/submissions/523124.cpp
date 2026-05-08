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
#define show4(x,y,z, a) cerr << #x << " is " << x << " " << #y << " is " << y << " " << #z << " is " << z << " " << #a << " is " << a << endl;
#define all(x) x.begin(), x.end()
#define discretize(x) sort(x.begin(), x.end()); x.erase(unique(x.begin(), x.end()), x.end());
#define FOR(i, x, n) for (ll i =x; i<=n; ++i) 
#define RFOR(i, x, n) for (ll i =x; i>=n; --i) 
using namespace std;
mt19937 rng(chrono::system_clock::now().time_since_epoch().count());
//using namespace __gnu_pbds;
//#define ordered_set tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>
//#define ordered_multiset tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update>
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<pi, ll> pii;
typedef pair<pi, pi> piii;

ll arr[500005];

struct seg
{
	ll l1, l2, r1, r2, maxo, maxe, cnt;
	ll st;
	seg(ll v = 0)
	{
		st = v;
		l2 = r1 = maxo = 0;
		l1 = r2 = maxe = 1;
		cnt = 1;
	}
	void reverse() {st^=1;}
	ll query()
	{
		if (st) return maxe;
		else return maxo;
	}
	seg operator + (const seg & other)
	{
		seg ret;
		ret.st = st;
		if ((st^(1- cnt%2)) != other.st) // dif
		{
			ret.cnt = cnt + other.cnt;
			if (cnt%2 == 0)
			{
				ret.maxe = max(maxe, other.maxe);
				ret.maxo = max(maxo, other.maxo);
				ret.maxo = max(ret.maxo, r2 + other.l1);
			}
			else
			{
				ret.maxe = max(maxe, other.maxo);
				ret.maxo = max(maxo, other.maxe);
				ret.maxe = max(ret.maxe, r2 + other.l1);
				
			}
			ret.l1  = l1, ret.l2 = l2, ret.r1 = other.r1, ret.r2 = other.r2;
			if (cnt == 1) ret.l2 = other.l1;
			if (other.cnt==1) ret.r1 = r2;
			
		}
		else // same
		{
			ret.cnt = cnt + other.cnt -1;
			if (cnt%2==0)
			{
				ret.maxe = max(maxe, other.maxo);
				ret.maxo = max(maxo, other.maxe);
				ret.maxe = max(ret.maxe, r1 + r2 + other.l1 );
				ret.maxo = max(ret.maxo, r2 + other.l1  + other.l2);
			}
			else
			{
				ret.maxe = max(maxe, other.maxe);
				ret.maxo = max(maxo, other.maxo);
				ret.maxo = max(ret.maxo, r1 + r2 + other.l1 );
				ret.maxe = max(ret.maxe, r2 + other.l1  + other.l2);
			}
			
			ret.l1  = l1, ret.l2 = l2, ret.r1 = other.r1, ret.r2 = other.r2;
			if (cnt == 1) ret.l1+=other.l1, ret.l2 = other.l2;
			else if (cnt==2) ret.l2 += other.l1;
			if (other.cnt==1) ret.r2 += r2, ret.r1 = r1;
			else if (other.cnt==2) ret.r1 += r2;
		}
		return ret;
	}
	
};

struct node{

    int s, e, m; 
    seg val; 
    ll lazy; 
    node *l, *r; 
	node (int S, int E)
	{ 
       s = S, e = E, m = (s+e)/2, lazy = 0;
       if (s!=e)
       {
		   l= new node(s, m);
		   r = new node(m+1, e);
		   val = l->val + r->val;
	   }
	   else {val = seg(arr[s]);}
 
    }
    
 
	void propogate()
	{
       if (lazy==0) return; 
       val.reverse();
       if (s != e){ 
           l->lazy^=lazy;
           r->lazy^=lazy;
       }
       lazy=0; 
    }
	void update(int S, int E)
	{ 
	   propogate();
       if(s==S && e==E) lazy^=1;
       else{ 
           if(E <= m) l->update(S, E); 
           else if (m < S) r->update(S, E); 
           else l->update(S, m),r->update(m+1, E);
           l->propogate(),r->propogate();
           val = l->val + r->val;
       }
    }
	seg query(int S, int E)
	{

       propogate(); 
       if(s == S && e == E) return val;
       if(E <= m) return l->query(S, E); 
       else if(S >= m+1) return r->query(S, E); 
       else return l->query(S, m)+r->query(m+1, E);
   }

} *root;

int main()
{
	ll n, q, l, r;
	char c;
	input2(n, q);
	for (ll i=1; i<=n; ++i) 
	{
		cin >> c;
		if (c=='<') arr[i] = 0;
		else arr[i]=1;
	}
	root = new node(1, n);
	while (q--)
	{
		input2(l, r);
		root->update(l, r);
		seg x = root->query(l, r);
		//show(x.st);
		//show3(x.maxo, x.maxe, x.cnt);
		//show2(x.l1, x.l2);
		//show2(x.r1, x.r2);
		print(max(1LL, root->query(l, r).query()), '\n');
	}
	return 0;
}

