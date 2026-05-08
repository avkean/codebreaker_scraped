#include <bits/stdc++.h>
#define ll long long
#define vll vector<ll>
#define pll pair<ll, ll>
using namespace std;

int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    ll n;
    cin>>n;
    vll arr(n);
    map<ll,vll>m;
    for(ll i = 0; i<n; i++){
        cin>>arr[i];
        m[arr[i]].push_back(i);
    }
    multiset<ll> highest,s;
    s.insert(-1);
    s.insert(n);
    highest.insert(n);
    ll res = INT_MIN;
    for(auto &[i,v]:m){
        res = max(res,*--highest.end()*i);
        for(auto &j:v){
            s.insert(j);
            auto it = s.lower_bound(j);
            highest.erase(highest.lower_bound(*next(it)-*prev(it)-1));
            highest.insert(j-1-*prev(it));
            highest.insert(*next(it)-j-1);
        }
    }
    cout<<res<<endl;
    return 0;
}
