#include <bits/stdc++.h>
using namespace std;
#define int long long
#define ed "\n"
#define Nmax 100009
#define INF LLONG_MAX
#define MOD 1000000007
#define all(x) x.begin(), x.end()
#define rep(i,j,n) for(int i=(j);i<((int)n);i++)
#define rep1(i,n) for(int i=1;i<=((int)n);i++)
#define fastio ios::sync_with_stdio(false);cin.tie(nullptr);

signed main(){
    fastio

    int n, d; cin >> n >> d;
    vector<int> time;
    rep(i,0,n){
        int x; cin >> x;
        time.push_back(x);
    } 
    
    sort(all(time));
    
    int ans = INF;
    rep(i,0,n){
        int latest = time[i] - d*(i+1);
        ans = min(ans,latest);
    }
    if (ans < 0) cout << -1 << ed;
    else cout << ans << ed;
}