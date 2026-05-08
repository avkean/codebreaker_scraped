#include<bits/stdc++.h>
using namespace std;using ll=long long;int main(){ios::sync_with_stdio(0);cin.tie(0);
ll l=1e18;set<ll>r;r.insert(1);
vector<ll>p={2,3,5,7};for(ll x:p){vector<ll>n;for(ll y:r){ll c=y;while(l/x>=c){c*=x;n.push_back(c);}}r.insert(n.begin(),n.end());}
vector<ll>h(r.begin(),r.end());sort(h.begin(),h.end());int q;cin>>q;while(q--){ll a,b;cin>>a>>b;cout<<distance(lower_bound(h.begin(),h.end(),a),upper_bound(h.begin(),h.end(),b))<<'\n';}}