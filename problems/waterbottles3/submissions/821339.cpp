#include <bits/stdc++.h>
using namespace std;
#define int long long
int n,q,x;

signed main(){
    ios_base::sync_with_stdio(0);cin.tie(0);
    cin>>n>>q>>x; 

    int ans=0;

    vector<int> a(n);

    for(int i=0;i<n;i++){
        cin>>a[i];
        if(x>a[i]) ans+=x-a[i];
    }

    // cout<<"ans: "<<ans<<endl;

    while(q--){
        int j,b; cin>>j>>b; j--;

        ans-=max(0ll, x-a[j]);
        ans+=max(0ll, x-b);

        // if(a[j]>=x && x>b) ans+=x-b;
        // else if(b>=x && x>a[j]) ans-=x-a[j];
        // else if()

        a[j]=b;


        cout<<ans<<"\n";
        // for(int i:a) cout<<i<<" ";
        // cout<<endl;
    }
}

// 5 3 1
// 0 0 1 0 1
//  4 1
// 3 0
// 5 0