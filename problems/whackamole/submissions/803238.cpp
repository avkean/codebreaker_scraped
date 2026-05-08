#include <bits/stdc++.h>
using namespace std;
#define int long long
const int INF=1e11;
int n,k;

int calc(int x, vector<int> a){
    int seconds=0;
    while(x>0){
        auto it=upper_bound(begin(a),end(a),x);
        int count=it-begin(a);

        if(count==0 && x>0) return INF;

        seconds++;
        x-=count;
    }

    return seconds;
}

signed main(){
    ios_base::sync_with_stdio(0);cin.tie(0);
    cin>>n>>k;

    vector<int> a(n);
    for(int i=0;i<n;i++) cin>>a[i];

    // cout<<calc(12874,a);

    int lo=1, hi=n*k+1;
    while(lo<hi){
        int mid=lo+(hi-lo)/2;

        int seconds=calc(mid,a);
        seconds--;
        // cout<<"mid: "<<mid<<" seconds: "<<seconds<<endl;
        // cout<<"before lo: "<<lo<<" hi: "<<hi<<endl;

        if(seconds>k) hi=mid-1;
        else if(seconds==k) hi=mid;
        else if(seconds<k) lo=mid+1;
        // else lo=mid; 
        // cout<<"after lo: "<<lo<<" hi: "<<hi<<endl<<endl;
    }

    cout<<lo;
}