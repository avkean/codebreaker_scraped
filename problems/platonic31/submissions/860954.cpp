// 道草を楽しめ 大いにな。ほしいものより大切なものが きっとそっちに ころがってる
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
using namespace std;
using i64 = int64_t;
using u32 = uint32_t;
using u64 = uint64_t;
using u128 = __uint128_t; // available on 64-bit targets

//defines
#define int long long
#define debug(x) cerr << "(" << #x << "=" << x << "," << __LINE__ << ")\n";
#define sz(x) (int)(x).size()
#define all(x) begin(x), end(x)
#define rep(i,a,b) for(int i=a;i<(b);i++)
#define fastio() ios_base::sync_with_stdio(false);cin.tie(NULL);

//constants
const int dx[4]{1, 0, -1, 0}, dy[4]{0, 1, 0, -1}; 
const char dir[4]{'D','R','U','L'};
const int maxn=2e5+5;
const double eps=1e-9;

//typedefs
typedef long long ll;
typedef pair<int, int> pii;
typedef vector<int> vi;
typedef vector<string> vs;

//Template
template<class T> using oset=tree<T, null_type, less<T>, rb_tree_tag,tree_order_statistics_node_update>;
template <typename T, auto M> struct Mod {
    using V = conditional_t<sizeof(T) <= 4, u64, u128>;
    static V inv(V x, V m) { return x > 1 ? m - inv(m % x, x) * m / x : 1; }
    make_unsigned_t<T> x;
    Mod() : x(0) {}
    Mod(auto y) : x(y % M) { x >= M ? x += M : x; }
    operator T() const { return x; }
    Mod operator-() const { return Mod() -= *this; }
    Mod operator+(auto rhs) const { return Mod(*this) += rhs; }
    Mod operator-(auto rhs) const { return Mod(*this) -= rhs; }
    Mod operator*(auto rhs) const { return Mod(*this) *= rhs; }
    Mod operator/(auto rhs) const { return Mod(*this) /= rhs; }
    Mod &operator+=(Mod rhs) { return (x += rhs.x) >= M ? x -= M : x, *this; }
    Mod &operator-=(Mod rhs) { return (x -= rhs.x) >= M ? x += M : x, *this; }
    Mod &operator*=(Mod rhs) { return x = x * V(rhs.x) % M, *this; }
    Mod &operator/=(Mod rhs) { return x = x * inv(rhs.x, M) % M, *this; }
    Mod pow(auto y) const { // O(log y) | 0^(-inf,0] -> 1
    Mod ans(1), base(*this);
    for (auto e = y < 0 ? ~y + u128(1) : +y; e; e >>= 1, base *= base) {
        e & 1 ? ans *= base : ans;
    }
    return y < 0 ? Mod(1) /= ans : ans;
    }
};

using mint = Mod<int, (int)(1e9+7)>;

void solve()
{
    int n;
    cin >> n;
    vector<int> a(n+5),b(n+5),c(n+5);
    for(int i=1;i<=n;i++)
    {
        cin >> a[i];
    }
    for(int i=1;i<=n;i++)
    {
        cin >> b[i];
    }
    for(int i=1;i<=n;i++)
    {
        cin >> c[i];
    }
    int dp[n+5][2][2][2];
    memset(dp,0x3f,sizeof(dp));
    dp[0][0][0][0]=0;
    for(int i=1;i<=n;i++)
    {
        if(dp[i-1][1][0][0]!=0x3f3f3f3f)//pop continue to kill
        {
            dp[i][1][0][0]=min(dp[i][1][0][0],dp[i-1][1][0][0]+a[i]);
        }
        if(dp[i-1][1][1][0]!=0x3f3f3f3f) // bs continue to kill
        {
            dp[i][1][1][0]=min(dp[i][1][1][0],dp[i-1][1][1][0]+b[i]);
        }
        if(dp[i-1][1][1][1]!=0x3f3f3f3f) // brian continue
        {
            dp[i][1][1][1]=min(dp[i][1][1][1],dp[i-1][1][1][1]+c[i]);
        }
        if(dp[i-1][1][1][0]!=0x3f3f3f3f) // brian first time
        {
            dp[i][1][1][1]=min(dp[i][1][1][1],dp[i-1][1][1][0]+c[i]);
        }
        if(dp[i-1][1][0][0]!=0x3f3f3f3f) // bs firt time
        {
            dp[i][1][1][0]=min(dp[i][1][1][0],dp[i-1][1][0][0]+b[i]);
        }
        if(dp[i-1][0][0][0]!=0x3f3f3f3f)//pop kills for the first time
        {
            dp[i][1][0][0]=min(dp[i][1][0][0],dp[i-1][0][0][0]+a[i]);
        }
    }
    cout << dp[n][1][1][1] << '\n';
}
signed main()
{
    fastio();
    int t=1;
    // cin >> t;
    while(t--)
    {
        solve();
    }

    return 0;
}