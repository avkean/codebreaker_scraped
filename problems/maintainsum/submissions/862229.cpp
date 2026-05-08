#include<bits/stdc++.h>
#define int long long
using namespace std;signed main(){ios::sync_with_stdio(0);cin.tie(0);int n,q;cin>>n>>q;vector<int>v(n);int s=0,a,b;while(q--){cin>>a>>b;s+=b-v[a-1];v[a-1]=b;cout<<s<<'\n';}}