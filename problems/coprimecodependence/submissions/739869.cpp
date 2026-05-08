#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int,int>
#define f first
#define s second
#define pb push_back
#define eb emplace_back

bool t(int a, int b){
	if(__gcd(a,b)==1)return true;
	else return false;
}

signed main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int n; cin>>n;
    vector<int> v(n);
    vector<int> o;
    int arr[1005];
    for(int i=0;i<1005;i++)arr[i]=-1;
    for(int i=0;i<n;i++){
        cin>>v[i];
        arr[v[i]]=i+1;
        if(v[i]==1)o.pb(i);
    }
    
    vector<pii> f; //value, index
    for(int i=0;i<1005;i++)if(arr[i]!=-1)f.eb(i,arr[i]);
    
    int s=f.size(), ans=-1;
    sort(o.begin(), o.end());
    if(o.size()>=2)ans=o[o.size()-1]+o[o.size()-2]+2;
    for(int i=0;i<s;i++)for(int j=0;j<s;j++)if(i!=j)if(t(f[i].f,f[j].f))ans=max(ans,f[i].s+f[j].s);
    cout<<ans;
}