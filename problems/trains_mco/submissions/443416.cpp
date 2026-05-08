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
//#define ordered_multiset tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update>
typedef long long ll;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<ll, pi> pii;
ll const INF  = LLONG_MAX/2;
ll n, a, b, c, d;
ll mapp[405][405];
ll hashing(ll x, ll y) {return x*n+y;}
pi dehash(ll x) {return mp(x/n, x%n);}
ll dx[4] = {0, 0, 1, -1};
ll dy[4] = {1, -1, 0, 0};
int main()
{
	cin >> n >> a >> b >> c >> d;
	a--; b--; c--; d--;
	swap(a,b); swap(c,d);
	for (ll i=0; i<n; ++i) {for (ll j=0; j<n; ++j) {cin >> mapp[i][j]; }}
	if (mapp[a][b]==-1) {print(-1LL, '\n'); exit(0);}
	vector<ll> dist(n*n, INF);
	dist[hashing(a,b)] = mapp[a][b];
	vector<bool> visited(n*n, false);
	priority_queue<pi, vector<pi>, greater<pi> > pq;
	pq.push(mp(dist[hashing(a,b)], hashing(a,b)));
	while (pq.size())
	{
		ll d = pq.top().f, c = pq.top().s;
		//show2(d, c);
		pq.pop();
		if (visited[c]) continue;
		visited[c] = true;
		ll x = dehash(c).f, y = dehash(c).s;
		//show2(x, y);
		for (ll i=0; i<4; ++i)
		{
			ll newx = x+dx[i], newy = y+dy[i];
			if (newx<0 || newx>=n || newy<0 || newy>=n || mapp[newx][newy]==-1) continue;
			//assert(mapp[newx][newy]!=-1);
			if (dist[hashing(newx, newy)]>d+mapp[newx][newy])
			{
				dist[hashing(newx, newy)]=d+mapp[newx][newy];
				pq.push(mp(dist[hashing(newx, newy)] , hashing(newx, newy)));
			}
		}
	}
	//show(hashing(c,d));
	//show3(c,d, dist[hashing(c,d)]);
	print((dist[hashing(c,d)]>=INF? -1LL:dist[hashing(c,d)]), '\n');

	return 0;
}
