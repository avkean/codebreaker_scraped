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
typedef unsigned long long ull;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<ll, pi> pii;
typedef pair<pi, pi> piii;

ll const INF = 1e13;
ll dx[4] = {0, 0, 1, -1};
ll dy[4] = {1, -1, 0, 0};
pi sp, ep;

int main()
{
	ll n, s;
	input2(n, s);
	vector<string> mapp(n);
	for (ll i=0; i<n; ++i) cin >> mapp[i];
	vector<vector<ll> >ban(n, vector<ll> (n, INF));
	queue<pi> q;
	for (ll i=0; i<n; ++i) for (ll j=0; j<n; ++j) 
	{
		if (mapp[i][j]=='F') {q.push(mp(i, j)); ban[i][j] = 0;}
		if(mapp[i][j]=='B')sp = mp(i, j);
		if (mapp[i][j]=='T') ep = mp(i, j);
	}
	while (q.size())
	{
		pi now = q.front();
		q.pop();
		for (ll i=0; i<4; ++i)
		{
			ll newx = now.f + dx[i], newy = now.s + dy[i];
			if (newx < 0 || newx >= n || newy < 0 || newy >=n || mapp[newx][newy]=='H'  || mapp[newx][newy]=='T'|| ban[newx][newy] <= ban[now.f][now.s] + 1) continue;
			ban[newx][newy] = ban[now.f][now.s] + 1;
			q.push(mp(newx, newy));
		}
	}
	ll lo = -1, hi = ban[sp.f][sp.s]+5;
	while (lo!=hi)
	{
		ll mid = (lo+hi+1)/2;
		vector<vector<ll> > dist(n, vector<ll> (n, INF));
		queue<pi> q;
		dist[sp.f][sp.s] = s*mid;
		if (ban[sp.f][sp.s] <= mid) dist[sp.f][sp.s] = INF;
		q.push(sp);
		while (q.size())
		{
			pi now = q.front();
			q.pop();
			for (ll i=0; i<4; ++i)
			{
				ll newx = now.f + dx[i], newy = now.s + dy[i];
				if (newx < 0 || newx >= n || newy < 0 || newy >=n || mapp[newx][newy]=='H' || dist[newx][newy] <= dist[now.f][now.s] + 1 || ban[newx][newy] <= (dist[now.f][now.s] + 1)/s) continue;
				dist[newx][newy] = dist[now.f][now.s] + 1;
				q.push(mp(newx, newy));
			}
		}
		if (dist[ep.f][ep.s]< INF) lo = mid;
		else hi = mid-1;
	}
	print(lo, '\n');
	
	return 0;
}

