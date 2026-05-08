#include <bits/stdc++.h>
//#include "includeall.h"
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
#pragma GCC optimize("Ofast","unroll-loops")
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
typedef pair<ll, pi> pii;
typedef pair<pi, pi> piii;
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());


struct Node {
    ll val, ind;
    Node * l, * r;
 
    Node(ll x, ll in ): val(x), ind(in), l(nullptr), r(nullptr) {}
    Node(Node * l1, Node * rr) {
        l = l1, r = rr;
        val = 0;
        ind = 0;
        if (l) {
            val += l -> val;
            ind += l -> ind;
        }
        if (r) {
            val += r -> val;
            ind += r -> ind;
        }
    }
    Node(Node * cp): val(cp -> val), ind(cp -> ind), l(cp -> l), r(cp -> r) {}
};
 
ll n, q;
ll a[250001], p[250005];
Node * root[250001];
 
Node * build(int l, int r) {
    if (l == r) return new Node(0LL, 0LL);
    int mid = (l + r) / 2;
    return new Node(build(l, mid), build(mid + 1, r));
}
 
Node * update(Node * node, int val, int pos, int l = 1, int r = n) {
    if (l == r) return new Node(val, 1);
    int mid = (l + r) / 2;
    if (pos > mid)
        return new Node(node -> l, update(node -> r, val, pos, mid + 1, r));
    else return new Node(update(node -> l, val, pos, l, mid), node -> r);
}
 
pi query(Node * node, int a, int b, int l = 1, int r = n) {
    if (l > b || r < a) return mp(0, 0);
    if (l >= a && r <= b) return mp(node -> val, node -> ind);
    int mid = (l + r) / 2;
    pi x = query(node -> l, a, b, l, mid), y = query(node -> r, a, b, mid + 1, r);
    return mp(x.f + y.f, x.s + y.s);
}

ll getk(Node * mx, Node * mn, ll k, ll l = 1, ll r = n)
{
	//show3(k, l, r);
	if (l==r) return l;
	ll mid = (l + r) >> 1;
	if (mx->l->ind - mn->l->ind >= k) return getk(mx->l, mn->l, k, l, mid);
	return getk(mx->r, mn->r, k - (mx->l->ind - mn->l->ind), mid + 1, r); 
}

ll getv(Node * mx, Node * mn, ll v, ll l = 1, ll r = n, ll idx=  1)
{
	//show2(l, r);
	//show(mx->val - mn->val);
	if (l==r) return ((l!=idx &&  v < mx->val - mn->val)?0:1);
	ll mid = (l + r) >> 1;
	ll add = mx->l->val - mn->l->val - ((idx <= mid && idx >= l)?a[idx]:0);
	if (v >= add) return getv(mx->r, mn->r, v + add, mid + 1, r, idx);
	if (!getv(mx->l, mn->l, v, l, mid, idx)) return 0;
	return getv(mx->r, mn->r, v + add, mid + 1, r, idx);
}


bool can(ll l, ll r, ll mid, ll k)
{
	ll idx = getk(root[r], root[l-1], mid - l + 1);
	return getv(root[r], root[l-1], a[idx] - k, 1, n, idx);
	
}

int main()
{
	cin.tie(nullptr);
	cout.tie(nullptr);
	ios::sync_with_stdio(false);
	cin >> n >> q;
	vector<pi> vv;
	root[0] = build(1, n);
	for (ll i=1; i<=n; ++i) 
	{
		ll x;
		cin >> x;
		vv.pb(mp(x, i));
	}
	sort(all(vv));
	for (ll i=0; i<n; ++i) a[i + 1] = vv[i].f, p[vv[i].s] = i + 1;
	for (ll i=1; i<=n; ++i) root[i] = update(root[i-1],a[p[i]], p[i]);
	while (q--)
	{
		//show(q);
		ll l, r, k;
		cin >> l >> r >> k;
		ll lo = l, hi = r + 1;
		while (lo!=hi)
		{
			ll mid = (lo + hi) >> 1;
			//mid = 2;
			//show(mid);
			if (can(l, r, mid, k)) hi = mid;
			else lo = mid + 1;
			//break;
		}
		cout << r- hi + 1 << endl;
		//break;
	}
	
	return 0;
}

