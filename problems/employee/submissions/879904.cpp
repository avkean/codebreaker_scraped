#include <bits/stdc++.h>
using namespace std;
#define ll long long int
#define fi first
#define se second


int main(){
    int n; cin>>n;
    vector<int> a(n);
    for(int i=1;i<n;i++) cin>>a[i];
    vector<int> p(n);
    p[0]=1;
    int ans=1;
    for(int i=1;i<n;i++){
        p[i]=p[a[i]]+1;
        ans=max(p[i],ans);
    }
    cout<<ans;
}
