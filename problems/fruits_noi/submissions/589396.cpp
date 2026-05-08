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

struct state
{
	ll v, t, from;
	state(ll _v = 0, ll _t = 0, ll _from = 0) {v = _v, t = _t, from = _from;}
};

ll ps[400005], ans[400005];

ll eval(state & now, ll choose, ll maxt) {return now.v + ps[maxt] - ps[max(now.t, maxt - (choose - now.from))];}


int main()
{
	ll n;
	cin >> n;
	vector<ll> a(n + 1), fix(n + 1, 0), c(n + 1), freeidx, freec, fixedidx;
	vector<pi> fixed;
	for (ll i=0; i<n; ++i) {cin >> a[i]; if (a[i]!=-1) fix[a[i]] = 1;}
	for (ll i=1; i<=n; ++i) cin >> c[i];
	freeidx.pb(0); freec.pb(0);
	for (ll i=1; i<=n; ++i) if (!fix[i]) {freeidx.pb(i); freec.pb(c[i]);}
	// remove useless fruit: nvr contribute to ans
	ll ptr = 0, maxx = 0;
	for (ll i=0; i<n; ++i)
	{
		if (a[i]==-1) maxx = max(maxx, freeidx[++ptr]);
		else if (a[i] < maxx) c[a[i]] = 0, ans[i] = -69;
		else {fixed.pb(mp(a[i], c[a[i]])); fixedidx.pb(ptr); maxx = max(maxx, a[i]);}
	}
	// discretize
	for (ll i=0; i<fixed.size(); ++i) fixed[i].f = lb(all(freeidx), fixed[i].f)-freeidx.begin() - 1;
	ps[0] = 0;
	for (ll i=1; i<freeidx.size(); ++i) ps[i] = ps[i-1] + freec[i], freeidx[i] = i;
	deque<state> dq(1);
	ll fixed_ptr = 0;
	ptr = 0;
	for (ll i=1; i<=freeidx.size(); ++i)
	{
		ll prevv = 0;
		// add fixed fruit
		while (fixed_ptr < fixedidx.size() && fixedidx[fixed_ptr] < i)
		{
			dq.pb(state(1e18, freeidx.size(), i-1));
			while (dq.size() -1 > 0) // remove banned state i.e. <= maxt
			{
				ll maxtnow = (dq[1].t + i - 1 - dq[1].from) - 1;
				if (maxtnow > fixed[fixed_ptr].f)
				{
					// some contribute to prevv
					if (dq[0].t <= fixed[fixed_ptr].f) prevv = max(prevv, eval(dq[0], i-1, fixed[fixed_ptr].f));
					break;
				}
				prevv = max(prevv, eval(dq[0], i-1, maxtnow));
				dq.pop_front();
			}
			state newdp = state(prevv + fixed[fixed_ptr].s,  fixed[fixed_ptr].f, fixedidx[fixed_ptr]);
			// remove unoptimal state
			while (dq.size() -1 > 0)
			{
				ll maxtnow = (dq[1].t + i - 1 - dq[1].from) - 1;
				if (eval(dq[0], i-1, maxtnow) <= newdp.v) {dq.pop_front();}
				else
				{
					ll lo = dq[0].t + (i-1) - dq[0].from, hi = dq[1].t + (i-1) - dq[1].from - 1;
					while (lo!=hi)
					{
						ll mid = (lo + hi) >> 1;
						if (eval(dq[0], i-1, mid) <= newdp.v) lo = mid + 1;
						else hi = mid;
					}
					dq[0].t = lo - (i-1) + dq[0].from;
					break;
				}
			}
			dq.pop_back(); // dummy
			dq.push_front(newdp);
			ans[ptr++] = eval(dq.back(), i-1, freeidx.back());
			while (ptr < n && ans[ptr]==-69) ptr++;
			fixed_ptr++;
		}
		// add free fruit
		if (i!= freeidx.size())
		{
			while (dq.size() -1 > 0) // cht, remove unoptimal state
			{
				if (eval(dq.back(), i, freeidx.back()) <= eval(dq[dq.size()-2], i, freeidx.back())) dq.pop_back();
				else break;
			}
			if (dq[0].t > i) dq.push_front(state(dq[0].v, dq[0].t, i));
			ans[ptr++] = eval(dq.back(), i,  freeidx.back());
			while (ptr < n && ans[ptr]==-69) ptr++;
		}

	}
	// propogate answer
	for (ll i=0; i<n; ++i) if (ans[i]==-69){ ans[i] = ans[i-1]; }
	for (ll i=0; i<n; ++i) cout << ans[i] << ' ';
	cout << '\n';
	
	return 0;
}

