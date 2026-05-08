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

    int n; cin >> n;
    vector<int> v1, v2;
   
    int x;
    rep(i,0,n){
        cin >> x;
        v1.push_back(x);
    }
    rep(i,0,n){
        cin >> x;
        v2.push_back(x);
    }
   
    sort(all(v1));
    sort(all(v2), greater<int>());
   
    int ans = 0;
    rep(i,0,n){
        ans += v1[i]*v2[i];
    }
    cout << ans << ed;
}