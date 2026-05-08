#include <bits/stdc++.h>

using namespace std;

#define int long long
#define pb push_back
#define elif else if
#define haruka ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);
#define pqa priority_queue<int, vector<int>,greater<int> >
#define f(i,n) for(int i = 0; i < n;i++)
#define endl "\n"
#define sz(x) ((int)x.size())
#define all(v) (v).begin(),(v).end()
#define pi pair<int,int>
#define mem(v,x) memset(v,(long long)(x), sizeof(v))
#define inf LLONG_MAX/20
int n,d;

bool check(int x){
    int t = 0;
    //edge case: mid = 0 have to handle separately
    //case when n < d, can teleport all
    for(int i = 1; i <= n; i++){
        int cur = i/x;
        if(i % x != 0) cur++;
        if(t + cur > d){
            if((i-1) + d < n){
                return false;
            }else{
                return true;
            }
        }
        t += cur;
    }
    return true;
}

void solve(){
	cin>>n>>d;
    
    if(n < d){
        cout << 0; return;
    }elif(2 * d < n){
        cout << -1;
        return;
    }

    int l = 1; int r = (long long)1e9;
    while(l < r){
        int mid = (l+r)/2;
        if(check(mid)){
            r = mid;
        }else{
            l = mid + 1;
        }
    }
    cout << l;
}

signed main(){
	haruka;
	solve();
}
