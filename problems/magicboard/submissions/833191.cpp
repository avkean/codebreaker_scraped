#include <bits/stdc++.h>
#include <limits.h>
using namespace std;

#define int long long
#define pb push_back
#define elif else if
#define haruka ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);
#define pqa priority_queue<int, vector<int>,greater<int> >
#define f(i,n) for(int i = 0; i < n;i++)
#define f1(i,n) for(int i = 0; i <= n; i++)
#define endl "\n"
#define all(v) (v).begin(),(v).end()
#define sz(x) ((int)x.size())
#define prock cout << "prock" << endl;
#define MAX 2000007
#define inf (int)INFINITY


void solve(){
    int n;cin>>n;
    int xgrid[n+8]; memset(xgrid,(int)0,sizeof(xgrid));
    int ygrid[n+8]; memset(ygrid,(int)0, sizeof(ygrid));
    vector<int> x,y;
    set<int> xveil; set<int> yveil;
    for(int i = 1; i <= n; i++){
        xveil.insert(i);
        yveil.insert(i);
    }
    f(i,n){
        f(z,n){
            char temp;cin>>temp;
            if(temp == '1'){
                x.pb(z+1);xgrid[z+1] += 1;
                xveil.erase(z+1);
                y.pb(i+1);ygrid[i+1] += 1;
                yveil.erase(i+1);

            }
        }
    }
    int res =0;
	sort(all(x));
	sort(all(y));
    for(auto item : x){
        if(xgrid[item] > 1){
            auto it = xveil.lower_bound(0);
            int t = *it;
            res += abs(item - t);
            xveil.erase(t);
            xgrid[item] -= 1;
            xgrid[t] += 1;
        }
    }
    for(auto item :y){
        if(ygrid[item] > 1){
            auto it = yveil.lower_bound(0);
            int t = *it;
            //cout << t << endl;
            res += abs(item - t);
            yveil.erase(t);
            ygrid[item] -= 1;
            ygrid[t] += 1;
        }
    }
    cout << res;
}
signed main() {
    haruka;
    solve();
}
