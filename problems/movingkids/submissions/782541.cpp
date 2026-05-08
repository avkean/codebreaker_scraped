// the road to greatness can take you to the edge

#include<bits/stdc++.h>
using namespace std;
#pragma GCC optimize("O3","unroll-loops")

// defines
#define int long long
#define inf LLONG_MAX/20
#define fastio() ios_base::sync_with_stdio(false);cin.tie(0);cout.tie(0);
#define pb(x) push_back(x)
#define pf(y) push_front(y)
#define popb pop_back
#define popf pop_front
#define fr front
#define bk back
#define fi first
#define se second

// typedefs
typedef pair<int,int> pi;

signed main(){
    fastio();
    int n;
    cin>>n;
    int arr[n];
    for(int i=0;i<n;i++){
        cin>>arr[i];
    }
    int s,e;
    for(int l=0;l<n;l++){
        if(arr[l]==1){
            s=l;
            break;
        }
    }
    for(int r=n-1;r>=0;r--){
        if(arr[r]==1){
            e=r;
            break;
        }
    }
    int ans=0;
    for(int i=s;i<=e;i++){
        if(arr[i]==0){
            ans++;
        }
    }
    cout<<ans<<'\n';
    return 0;
}