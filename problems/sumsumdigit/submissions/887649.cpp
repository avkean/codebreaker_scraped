#include<bits/stdc++.h>
using namespace std;using ll=long long;ll h[200001]={0};
ll s(ll x){ll j=0;while(x){j+=x%10;x/=10;}return j;}
int main(){ios::sync_with_stdio(0);cin.tie(0);for(ll i=1;i<200001;i++)h[i]=h[i-1]+s(i);ll n;int t;cin>>t;while(t--){cin>>n;cout<<h[n]<<'\n';}}