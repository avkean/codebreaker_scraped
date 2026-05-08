#include <bits/stdc++.h>
#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
using namespace std;
const int INF=1e9+7;

int n;
vector <int> a,b;
map <vector <int>,int> dp[10];

int rec(vector <int> v,int d){
    if(v==b) return d;
    if(d>n) return INF;
    if(dp[d].find(v)!=dp[d].end()) return dp[d][v];
    int res=INF;
    for(int i=0;i<n-1;i++){
        reverse(v.begin()+i,v.end());
        res=min(res,rec(v,d+1));
        reverse(v.begin()+i,v.end());
    }
    return dp[d][v]=res;
}

void solve(){
    a.clear();
    b.clear();
    cin >> n;
    for(int i=1;i<=n;i++){
        int x;
        cin >> x;
        a.push_back(x);
        b.push_back(x);
    }
    sort(b.begin(),b.end(),greater <int>());
    cout << rec(a,0) << "\n";
}

signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    int t;
    cin >> t;
    while(t--) solve();
}