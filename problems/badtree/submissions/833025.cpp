#include <bits/stdc++.h>
using namespace std;
#define ll long long
const ll MOD = 1e9 + 7;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    ll n;
    cin >> n;
    vector<ll> lst(n);
    for(ll i=0;i<n;i++){
        cin >> lst[i];
    }
    map<ll,ll> Tree;
    ll total=0;
    for(ll i:lst){
        auto itr=Tree.lower_bound(i);
        ll best=-1;
        if(itr!=Tree.end()) best=max(best,itr->second);
        if(itr!=Tree.begin()) best=max(best,prev(itr)->second);
        total+=best+1;
        Tree[i]=best+1;
    }
    cout << total;
    
}