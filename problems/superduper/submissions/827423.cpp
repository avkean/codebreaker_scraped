#include <bits/stdc++.h>
using namespace std;
#define int long long
int t;

bool cond(int mid,int k,int total){
    int x=((k+mid)+k)*(mid+1)/2;
    int y=total-x;

    // cout<<mid<<' '<<x<<' '<<y<<endl;

    return x<=y;
}

void solve(){
    int n,k;
    cin>>n>>k;
    int total=(k+n-1 + k)*n/2;

    //max index where left<right;
    int lo=0, hi=n-1;
    while(lo<hi){
        int mid=lo+(hi-lo+1)/2;
        if(cond(mid,k,total)) lo=mid;
        else hi=mid-1;
    }

    // cout<<"lo: "<<lo<<endl;

    int x=((k+lo)+k)*(lo+1)/2;
    int y=x+k+lo+1;

    // cout<<"x: "<<x<<" y: "<<y<<endl;

    int dx=max(total-x,x)-min(total-x,x);
    int dy=max(total-y,y)-min(total-y,y);

    cout<<min(dx,dy)<<"\n";
}

signed main(){
    ios_base::sync_with_stdio(0);cin.tie(0);
    cin>>t; while(t--) solve();
}

 