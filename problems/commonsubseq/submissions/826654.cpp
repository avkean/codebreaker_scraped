#include <bits/stdc++.h>
using namespace std;
#define int long long
int n;

signed main(){
    ios_base::sync_with_stdio(0);cin.tie(0);
    cin>>n;

    vector<int> a(n),b(n);
    for(int i=0;i<n;i++) cin>>a[i];
    for(int i=0;i<n;i++) cin>>b[i];

    int ans=0;

    for(int i=0;i<n;i++){
        for(int j=i+1;j<n;j++){

            for(int u=0;u<n;u++){
                for(int v=u+1;v<n;v++){
                    if(a[i]==b[u] && a[j]==b[v]) ans++;
                }
            }

        }
    }

    cout<<ans;
}

 