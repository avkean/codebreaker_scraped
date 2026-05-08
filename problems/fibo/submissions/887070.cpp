#pragma region meow
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define X first
#define Y second
#define endl '\n'
#define pii pair<int,int>
#define piii tuple<int,int,int>
#define pub push_back
#define pob pop_back
#define puf push_front
#define pof pop_front
#define lb lower_bound
#define ub upper_bound
#define vi vector<int>
#define vvi vector<vector<int>>
#define rep(x,start,end) for(int x=(start)-((start)>(end));x!=(end)-((start)>(end));((start)<(end)?x++:x--))
#define trav(a,x) for(auto& a : x)
#define all(x) x.begin(), x.end()
#define sz(x) (int)(x).size()
#define IO(s) freopen(s".in","r",stdin),freopen(s".out","w",stdout)
#define debug(x) cout << #x << ": " << x << '\n'
#define debug2(x, y) cout << #x << ": " << x << ' ' << #y << ": " << y << '\n'
#define debug3(x, y, z) cout << #x << ": " << x << ' ' << #y << ": " << y << ' ' << #z << ": " << z << '\n'
#define debug4(x, y, z, w) cout << #x << ": " << x << ' ' << #y << ": " << y << ' ' << #z << ": " << z << ' ' << #w << ": " << w << '\n'
struct I{I(){ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);}}i;
mt19937 rng(chrono::system_clock::now().time_since_epoch().count());
#pragma endregion

signed main() {
    int n;
    cin >> n;
    vi dp(n+1);
    dp[0]=0;
    dp[1]=1;
    cout << "0\n1\n";
    rep(i,2,n+1){
        dp[i]=dp[i-1]+dp[i-2];
        dp[i]%=998244353;
        cout << dp[i] << endl;
    }
}