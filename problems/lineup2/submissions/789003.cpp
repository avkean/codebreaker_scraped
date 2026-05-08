#include <bits/stdc++.h>
using namespace std;
#define int long long
int n,q;
signed main(){
    ios_base::sync_with_stdio(0);cin.tie(0);
    cin>>n>>q; vector<int> a;

    int t,x;
    while(q--){
        cin>>t;
        if(t==1) {cin>>x; a.push_back(x);}
        else a.pop_back();
    }

    if(a.empty()) cout<<0;
    else cout<<*max_element(begin(a),end(a));
}