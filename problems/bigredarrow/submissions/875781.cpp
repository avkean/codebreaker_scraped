#include<bits/stdc++.h>
#define int long long
using namespace std;
signed main(){ios_base::sync_with_stdio(0);cin.tie(NULL);cout.tie(NULL);int a,b;cin>>a>>b;vector<int>v(a);for(int i=0;i<a;i++)cin>>v[i];int c,d=0;while(b--){cin>>c;d+=c;d%=a;d=(d+a)%a;cout<<v[d]<<'\n';}
}