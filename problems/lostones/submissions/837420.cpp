#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main(){
    int n,k; cin>>n>>k;

    multiset<pair<int,int>> A; 
    for (int i = 0 ; i < n ; ++i){int x,y; cin>>x>>y; A.insert({x,y});}

    int ans = 0;
    for (int i = 0 ; i < k ; ++i){
        auto it = A.begin();
        pair<int,int> B = *it;

        ans += B.first;
        A.insert({B.first + B.second, B.second});
        A.erase(it);
    }

    cout<<ans;
}