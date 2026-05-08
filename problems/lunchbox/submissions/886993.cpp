#pragma region meow
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define x first
#define y second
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
    int N, m;
    cin >> N >> m;
    vi a(m);
    rep(i,0,m) cin >> a[i];
    sort(all(a));
    int sum=0, ans=0;
    rep(i,0,m){
        if(sum+a[i]<=N){
            sum+=a[i];
            ans++;
        } else {
            break;
        }
    }
    cout << ans;

}