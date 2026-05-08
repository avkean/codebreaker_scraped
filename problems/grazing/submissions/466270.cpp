#include <bits/stdc++.h>
//#include <ext/pb_ds/assoc_container.hpp>
//#include <ext/pb_ds/tree_policy.hpp>
//#include "bits_stdc++.h"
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
using namespace std;
//using namespace __gnu_pbds;
//#define ordered_set tree<int, null_type, less<int>, rb_tree_tag, tree_order_statistics_node_update>
//#define ordered_multiset tree<int, null_type, less_equal<int>, rb_tree_tag, tree_order_statistics_node_update>
typedef long long ll;
typedef __int128  sll;
typedef long double ld;
typedef pair<ld, ll> pd;
typedef pair<string, ll> psl;
typedef pair<ll, ll> pi;
typedef pair<ll, pi> pii;
typedef pair<pi, pi> piii;
ll k, x, y;
ll blk[6][6], visited[6][6] ;
ll dx[4] = {0,0,1,-1};
ll dy[4] = {1, -1, 0, 0};
ll counter = 0;
ll dfs(ll from, ll to)
{
	if (counter==25-k-1 && from==5 && to==5) return 1;
	if ((from==5 && to==5)) return 0;
	visited[from][to] = 1;
	counter++;
	ll ans = 0;
	for (ll i=0; i<4; ++i)
	{
		ll newx = from + dx[i], newy = to + dy[i];
		if (newx>=1 && newx<=5 && newy>=1 && newy<=5 && !visited[newx][newy] && !blk[newx][newy]) ans += dfs(newx, newy);
	}
	visited[from][to] = 0;
	counter--;
	return ans;
}
int main()
{
	for (ll i=1; i<=5; ++i) {fill(blk[i]+1, blk[i]+6, 0); fill(visited[i]+1, visited[i]+6, 0);}
	input(k);
	for (ll i=0; i<k; ++i) 
	{
		input2(x, y);
		blk[x][y] = true;
	}
	print(dfs(1, 1), '\n');
	return 0;
}

