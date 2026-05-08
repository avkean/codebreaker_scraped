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

ll const INF = 1e13;
ll dx[4] = {-1, 0, 1, 0};
ll dy[4] = {0, 1, 0, -1};

struct pc
{
	ll d, x, y, way;
	pc(ll a, ll b, ll c, ll z) {d = a, x = b, y = c, way = z;}
};

struct compare
{
	bool operator() (pc const&  a, pc const&  b)
	{
	return a.d > b.d; // least element come out first
	}
};

inline ll cal(ll x, ll y)
{
	if (x > y) swap(x, y);
	return min(y-x, x - y + 4);
}


int main()
{
	ll n, m, x, y, x2, y2;
	input2(n, m);
	ll dist[n+5][m+5][10];
	string mapp[n+5];
	for (ll i=0; i<n; ++i) 
	{
		cin >> mapp[i];
		for (ll j=0; j<m; ++j)  
		{
			for (ll k=0; k<4; ++k)dist[i][j][k] = INF;
			if (mapp[i][j]!='.' && mapp[i][j]!='*' && mapp[i][j]!='E') x = i, y = j;
			if (mapp[i][j]=='E') x2 = i, y2 = j;
		}
	}
	ll way;
	if (mapp[x][y]=='U') way = 0;
	else if (mapp[x][y]=='R') way = 1;
	else if (mapp[x][y]=='D') way = 2;
	else way = 3;
	priority_queue<pc, vector<pc>, compare> dq;
	dq.push(pc(0, x, y, way));
	dist[x][y][way] = 0;
	while (dq.size())
	{
		pc now = dq.top();
		dq.pop();
		ll x = now.x, y = now.y, way = now.way;
		//show3(x, y,way);
		for (ll i=0; i<4; ++i)
		{
			ll newx = x + dx[i], newy = y + dy[i];
			if (newx < 0 || newx >= n || newy < 0 || newy >= m || mapp[newx][newy]=='*') continue;
			if (dist[newx][newy][i] > dist[x][y][way] + cal(way, i))
			{
				dist[newx][newy][i] = dist[x][y][way] + cal(way, i);
				dq.push(pc(dist[newx][newy][i], newx, newy, i));
			}
		}
	}
	ll ans = min(min(dist[x2][y2][0], dist[x2][y2][1]),min(dist[x2][y2][2],dist[x2][y2][3]));
	if (ans == INF ) ans = -1;
	print(ans, '\n');
	
	
	return 0;
}
