#include <bits/stdc++.h>
using namespace std;
#define int long long
typedef pair<int,int> pi;
int n;

signed main(){
    ios_base::sync_with_stdio(0);cin.tie(0);
    cin>>n;

    vector<pi> dates(n);
    for(int i=0;i<n;i++){
        cin>>dates[i].first>>dates[i].second;
    }
    sort(begin(dates),end(dates));

    // for(auto [a,b]:dates) cout<<a<<' '<<b<<endl;

    int best=-1;

    for(auto [a,b]:dates){
        if(best<=b) best=b;
        else best=a;
    }

    cout<<best;
}