#include<bits/stdc++.h>
#define int long long
using namespace std;
signed main(){

    int n,m,a,b,c;
    cin>>n>>m>>a>>b>>c;
    vector<vector<pair<int,pair<int,int> > > > n1;
    a--;b--;c--;
    n1.resize(n);
    vector<int> da;
    da.assign(n,-1);
    vector<int> db;
    db.assign(n,-1);
    vector<int> dc;
    dc.assign(n,-1);
    for (int i = 0;i<m;i++){
        int w,x,y,z;
        cin>>w>>x>>y>>z;
        w--;x--;
        n1[w].push_back(make_pair(x,make_pair(y,z)));
        n1[x].push_back(make_pair(w,make_pair(y,z)));
    }
    priority_queue<pair<int,int>,vector<pair<int,int> > , greater<pair<int,int> > > pq;

    da[a] = 0;
    pq.push(make_pair(0,a));

    while (!pq.empty()){

        int a1 = pq.top().first;
        int b1 = pq.top().second;

        pq.pop();
        if (da[b1]!=a1) continue;
        for (int i = 0;i<n1[b1].size();i++){
            if (da[n1[b1][i].first]==-1 or da[n1[b1][i].first]>a1+n1[b1][i].second.first){
                da[n1[b1][i].first] = a1+n1[b1][i].second.first;
                pq.push(make_pair(a1+n1[b1][i].second.first,n1[b1][i].first));
            }
        }
    }
    db[b] = 0;
    pq.push(make_pair(0,b));
    while (!pq.empty()){
        int a1 = pq.top().first;
        int b1 = pq.top().second;

        pq.pop();
        if (db[b1]!=a1) continue;
        for (int i = 0;i<n1[b1].size();i++){
            if (db[n1[b1][i].first]==-1 or db[n1[b1][i].first]>a1+n1[b1][i].second.first+n1[b1][i].second.second){
                db[n1[b1][i].first] = a1+n1[b1][i].second.first+n1[b1][i].second.second;
                pq.push(make_pair(a1+n1[b1][i].second.first+n1[b1][i].second.second,n1[b1][i].first));
            }
        }
    }
    dc[c] = 0;
    pq.push(make_pair(0,c));
    int ans = -1;
    while (!pq.empty()){
        int a1 = pq.top().first;
        int b1 = pq.top().second;
        pq.pop();
        if (dc[b1]!=a1) continue;
        for (int i = 0;i<n1[b1].size();i++){

            if (dc[n1[b1][i].first]==-1 or dc[n1[b1][i].first]>a1+n1[b1][i].second.first){
                dc[n1[b1][i].first] = a1+n1[b1][i].second.first;
                pq.push(make_pair(a1+n1[b1][i].second.first,n1[b1][i].first));

            }
        }
    }
    for (int i = 0;i<n;i++){
        if (ans==-1) ans = da[i]+db[i]+dc[i];
        else ans = min(ans,da[i]+db[i]+dc[i]);
    }

   cout<<ans;



}