#include <iostream>
#include <vector>
#include <array>
#include <string>
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <map>
#include <unordered_map>
#include <set>
#include <unordered_set>
#include <stack>
#include <queue>
#include <deque>
#include <bitset>
#include <tuple>
#include <utility>
#include <numeric>
#include <functional>
#include <limits>
#include <climits>
#include <cassert>
#include <cstring>
#include <random>
#include <chrono>
#include <fstream>
using namespace std;

typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
typedef pair<ll, ll> pll;
typedef tuple<ll, ll, ll> tll;
typedef tuple<ll,ll,ll,ll> qll;
typedef tuple<ll,ll,ll,ll,ll> qtll;
typedef vector<int> vi;
typedef vector<vector<int> > vvi;
typedef vector<ll> vll;
typedef vector<vector<ll> > vvll;
typedef vector<vector<vector<ll> > > vvvll;
typedef vector<pair<ll,ll> > vpll;
typedef vector<vector<pair<ll,ll> > > vvpll;
typedef vector<tuple<ll,ll,ll> > vtll;
typedef vector<tuple<ll,ll,ll,ll> > vqll;
typedef vector<bool> vb;
typedef vector<vector<bool> > vvb;
typedef map<ll, ll> mpll;
typedef unordered_map<ll, ll> umpll;
typedef priority_queue<ll> pqmaxll;
typedef priority_queue<ll, vector<ll>, greater<ll> > pqminll;
typedef priority_queue<pll> pqmaxpll;
typedef priority_queue<pll, vector<pll>, greater<pll> > pqminpll;
#define fi first
#define se second
 
const long long INF = 1000000000000000067;
const long long M1 = 998244353;
const long long M2 = 1000000007;
const long long M3 = 1000000009;
const long long MAX_N = 100005;

/*
 * Obs 1: It is always optimal to solve the problem eket starts with
 * 
 * Obs 2: Eket can go left and then go right or vice versa. It is optimal to change directions at most once.
 * 
 * Obs 3: Let p be the starting problem. Suppose eket goes left and then goes right. It is always optimal to full solve the problems left of p.
 * Same thing can be said when going right then going left --> it is always optimal to full solve all problem to the right of p.
 * 
 * Let dpL[i][j] denote the maximum marks possible given that eket starts at problem i, is forced to go leftwards, and has only j time. Eket can choose to skip or solve problems along the way.
 * Let dpR[i][j] denote the maximum marks possible given that eket starts at problem i, is forced to go rightwards, and has only j time. Eket can choose to skip or solve problems along the way.
 * dpL and dpR doesn't add the marks given by problem i and skips it entirely.
 * 
 * Let fL(i, j) denote the maximum marks possible given that eket starts at problem i, is forced to go leftwards, only has j time, and he has to solve all problems along the way.
 * Let fR(i, j) denote the maximum marks possible given that eket starts at problem i, is forced to go rightwards, only has j time, and he has to solve all problems along the way.
 * fL and fR adds the marks given by problem i (because of obs 1).
 * 
 * Let best(i) denote the maximum marks possible given that eket starts at problem i and is forced to solve problem i.
 * 
 *                  t                                t
 * best(i) = max { max { fR(i, k) + dpL[i][t-k] } + max { fL(i, k) + dpR[i][t-k] } }
 *                 k=2                              k=2
 *                    
 *                     n
 * Answer is given by max { best(i) }
 *                    i=1
 * 
 * Transitions:
 * fL(i, j) = fL(i-1, j-2) + m[i] (j >= 2)
 * fR(i, j) = fR(i+1, j-2) + m[i] (j >= 2)
 * 
 * dpL[i][j] = max { dpL[i-1][j-1], dpL[i-1][j-2] + m[i-1] }
 * dpR[i][j] = max { dpR[i+1][j-1], dpR[i+1][j+2] + m[i+1] }
 * 
 * 
 * Obs 4:
 * fL(i, j) and fR(i, j) are monotonic functions.
 * dpL[i](j) and dpR[i](j) are monotonic functions.
 * 
 * 
 * Obs 5:
 * Don't care about Obs 2, it's always optimal to not change directions
 * 
 * Obs 6:
 * Let C(l, r) be the sum of the largest (2t - (r-l+1)) elements in the range [l, r].
 * 
 * Lemma: C(a, d) + C(b, c) <= C(a, c) + C(b, d), a <= b <= c <= d
 * 
 * Let S(l, r) denote the sum of values in the range [l, r]
 * Let F(l, r) denote the sum of the smallest 2((r-l+1) - t) elelemts in the range [l, r].
 *
 * C(a, d) + C(b, c) >= C(a, c) + C(b, d)
 * (S-F)(a, d) + (S-F)(b, c) >= (S-F)(a, c) + (S-F)(b, d)
 * 
 * S(a, d) + S(b, c) - F(a, d) - F(b, c) >= S(a, c) + S(b, d) - F(a, c) - F(b, d)
 * 
 * As S(a, d) + S(b, c) = S(a, c) + S(b, d),
 * F(a, d) + F(b, c) <= F(a, c) + F(b, d) --> this needs to be proven
 * 
 * If for all l, r, 
 * F(l, r+1) + F(l+1, r) <= F(l, r) + F(l+1, r+1) --- (1)
 * then
 * F(a, d) + F(b, c) <= F(a, c) + F(b, d) is true by induction.
 * 
 * Define DL(l, r) = F(l+1, r) - F(l, r) and DR(l, r) = F(l, r+1) - F(l, r)
 * 
 * From (1):
 * F(l, r+1) - F(l, r) <= F(l+1, r+1) - F(l+1, r)
 * DR(l, r) <= DR(l+1, r)
 * ==> adding a new element a_(r+1) increases F less when the interval starts at a larger l.
 * ==> diminishing returns
 * 
 * Case 1: a_(r+1) is large
 * Thus DR(l, r) = DR(l+1, r) = 0 ==> DR(l, r) <= DR(l+1, r)
 * 
 * Case 2: a_(r+1) is small
 * DR(l, r) = DR(l, r+1) + a_(r+1) - (previous (2(r-l+1) - 2t)th smallest element)
 * 
 * smallest (2(r-l+1) - 2t)th element in [l, r] >= smallest (2(r-l+1) - 2t)th smallest element in [l+1, r] because 2 more elements are chosen for [l, r] than [l+1, r], so the restriction to be the (2(r-l+1) - 2t)th smallest is less strict in [l, r].
 * ==> DR(l, r) <= DR(l+1, r) <=> Equation (1) is true <=> Lemma is true.
 * 
 * Thus C(l, r) obeys the quadrangle inequality.
 * 
 * Yey use segment tree
 * 
 */
 
ll n, t;
ll a[MAX_N], order[MAX_N], rorder[MAX_N], bst[MAX_N];
ll val[4*MAX_N], cnt[4*MAX_N];
ll currL = 0, currR = -1;
	
void update(ll node, ll tl, ll tr, ll idx, ll v, ll c) {
	if (tl == tr) {
		val[node] = v;
		cnt[node] = c;
		return;
	}
	ll tm = (tl + tr) / 2;
	if (idx <= tm) update(node*2, tl, tm, idx, v, c);
	else update(node*2+1, tm+1, tr, idx, v, c);
	val[node] = val[node*2] + val[node*2+1];
	cnt[node] = cnt[node*2] + cnt[node*2+1];
}
	
inline void activate(ll idx) { update(1, 0, n - 1, rorder[idx], a[idx], 1); }
inline void deactivate(ll idx) { update(1, 0, n - 1, rorder[idx], 0, 0); }
	
// returns the sum of k largest elements
ll query(ll node, ll tl, ll tr, ll k) {
	if (k <= 0) return 0LL;
	if (cnt[node] <= k) return val[node];
	
	ll tm = (tl + tr) / 2;
	
	if (cnt[node*2+1] >= k) {
		return query(node*2+1, tm+1, tr, k);
	}
	
	return val[node*2+1] + query(node*2, tl, tm, k - cnt[node*2+1]);
}
	
inline ll query(ll k) { return query(1, 0, n - 1, k); }


void dnc(ll l, ll r, ll optl, ll optr) {
	//cout << "l: " << l << ", r: " << r << "\n";
	if (l > r) return;
	
	ll mid = (l + r) / 2;
	
	bst[mid] = -INF;
	ll best_k = -1;
	
	for (ll k = optl; k <= min(mid, optr); k++) {
		while (currL > k) activate(--currL);
		while (currR < mid) activate(++currR);
		while (currL < k) deactivate(currL++);
		while (currR > mid) deactivate(currR--);
		
		
		ll val = query(2*t - (mid-k+1));
		if (val >= bst[mid]) {
			bst[mid] = val;
			best_k = k;
		}
	}
	
	dnc(l, mid-1, optl, best_k);
	dnc(mid+1, r, best_k, optr);
}

void solve() {
	cin >> n >> t;
	
	for (ll i = 0; i < n; i++) cin >> a[i];
	
	iota(order, order+n, 0);
	sort(order, order+n, [&](const ll &x, const ll &y){
		return a[x] < a[y];
	});
	
	for (ll i = 0; i < n; i++) rorder[order[i]] = i;
	
	dnc(0, n - 1, 0, n - 1);
	
	ll mx = 0;
	for (ll i = 0; i < n; i++) mx = max(mx, bst[i]);
	
	cout << mx << "\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    
    return 0;
}
