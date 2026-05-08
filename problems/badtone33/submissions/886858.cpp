#include<bits/stdc++.h>
using namespace std;
signed main(){
    priority_queue<pair<int,int> ,vector<pair<int,int> >, greater<pair<int,int> > >pq;
    pq.push(make_pair(0,0));
    int n,k;
    cin>>n>>k;
    vector<int> n1;
    n1.resize(n);
    for (int i = 0;i<n;i++) cin>>n1[i];
    sort(n1.begin(),n1.end());
    int c;
    for (int i = 0;i<=k;i++){
        int x = pq.top().first;
        c= x;
        int y = pq.top().second;
        pq.pop();
        if (y!=n) pq.push(make_pair(x+n1[y],y+1));
        if (y!=0) pq.push(make_pair(x+n1[y]-n1[y-1],y+1));

    }
    cout<<c<<"\n";
}
