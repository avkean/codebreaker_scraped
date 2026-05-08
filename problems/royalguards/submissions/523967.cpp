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

ll const INF = 1e13;

struct line{
    ll m,c;
    line(){
        m=0,c=-INF;
    }
    line(ll _m, ll _c){
        m=_m;
        c=_c;
    }
    ll operator ()(ll x){
        return m*x+c;
    }
};
struct node{
    ll s,e,m;
    line val;
    node *l,*r;
    node(ll _s, ll _e){
        s=_s;
        e=_e;
        m=(s+e)>>1;
        l= nullptr,r= nullptr;
    }
    void create(){
        l=new node(s,m);
        r=new node(m+1,e);
    }
	void update(line a){
        // change from < to > in 2 if statement below as needed
        if (a(s)>val(s)) swap(a,val); //keep the first s first
        if (val(e)>a(e)) return; //line wins everytime
        //val(s)>=a(s) always
        if (s==e) return;
        if (l==nullptr){
            create();
        }
        if (val(m)>a(m)){ 
            r->update(a);
        } else{
            swap(a,val);
            l->update(a);
        }
    }
    ll query(ll p){
        if (s==e) return val(p);
        if (l==nullptr) return val(p);
        if (p<=m) return max(val(p),l->query(p));
        return max(val(p),r->query(p)); // change min to max as needed
    }
}*root;



int main()
{
	ll n, k, tem;
	input2(n,k);
	root = new node(0, 1e9);
	ll ans = 0;
	for (ll i=0; i<n; ++i)
	{
		input(tem);
		ll dp = tem;
		dp = max(dp, (root->query(i) + i*i + tem*k)/k);
		root->update(line(-2*i, dp*k + i*i));
		ans = max(ans, dp);
	}
	print(ans, '\n');
	return 0;
}

