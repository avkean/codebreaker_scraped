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
typedef pair<ll, pi> pii;
typedef pair<pi, pi> piii;


ll dp[1000005][2][2];
ll const mod = 1e9 + 7;

int main()
{
ll n;
string x, y;
input(n);
cin >> x >> y;
reverse(all(y));
x = "p" + x; y = "p" + y;
FOR(i, 0, 2) FOR(j, 0, 2) dp[0][i][j] = 0;
dp[0][1][1] = 1;
for (ll i=1; i<=n; ++i)
{
for (ll j=0; j<2; ++j) for (ll k=0; k<2; ++k) dp[i][j][k] = 0;
for (ll j=0; j<2; ++j) for (ll k=0; k<2; ++k) for (ll num = 0; num <=9; ++num)
{
ll newj = j, newk = k;
if (newj == 1 && num > (x[i]-'0')) continue;
if (newj == 1 && num < (x[i]-'0')) newj = 0;
if (num > (y[i]-'0')) newk = 0;
if (num < (y[i]-'0')) newk = 1;
dp[i][newj][newk]  = (dp[i][newj][newk] +  dp[i-1][j][k])%mod;
}
}
print(dp[n][0][1] + dp[n][1][1], '\n');
return 0;
}