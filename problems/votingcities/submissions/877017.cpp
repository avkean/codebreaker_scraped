#include<bits/stdc++.h>
#define int long long
using namespace std;
vector<vector<pair<int,int> > > n1;
vector<pair<int,pair<int,int> > > n2;
vector<int>  n3;
vector<vector<int> > d;
vector<pair<int,int> > pa;
int mod(int x){
    while (x>=6) x-=6;
    return x;
}
signed main(){
    int n,e,k;
    cin>>n>>e>>k;
    n1.resize(n);
    n3.assign(n,0);
    d.resize(n);
        for (int i = 0;i<n;i++) d[i].assign(32,-1);

        priority_queue<pair<int,pair<int,int > > , vector< pair<int,pair<int,int> > > , greater<pair<int,pair<int,int > > > > pq;
    for (int i = 0;i<k;i++){
        int x;
        cin>>x;
        d[x][0] = 0;

        pq.push(make_pair(0,make_pair(x,0)));
    }
    for (int i = 0;i<e;i++){
        int a,b,c;
        cin>>a>>b>>c;
        n1[b].push_back(make_pair(a,c));
    }
        while (!pq.empty()){

            int a = pq.top().first;
            int b = pq.top().second.first;
            int c = pq.top().second.second;

            pq.pop();
            if (d[b][c]!=a) continue;
            for (int i = 0;i<n1[b].size();i++){
                if (d[n1[b][i].first][c]==-1 or d[n1[b][i].first][c]>a+n1[b][i].second){
                    d[n1[b][i].first][c] = a+n1[b][i].second;
                    pq.push(make_pair(a+n1[b][i].second,make_pair(n1[b][i].first,c)));
                }
                for (int j = 0;j<5;j++){
                    if (c>>j & 1) continue;
                    int c1 = c;
                    c1 = c1+(1<<j);
                    int c2 = (n1[b][i].second*10-n1[b][i].second*(j+1))/10;

                    if (d[n1[b][i].first][c1]==-1 or d[n1[b][i].first][c1]>a+c2){
                        d[n1[b][i].first][c1] = a+c2;
                        pq.push(make_pair(a+c2,make_pair(n1[b][i].first,c1)));
                    }
                }

            }
        }
    int q;
    cin>>q;
    for (int q1 = 0;q1<q;q1++){
        int x;
        vector<int> n4;
        n4.resize(5);
        cin>>x>>n4[0]>>n4[1]>>n4[2]>>n4[3]>>n4[4];
        int ans = -1;
        for (int i = 0;i<32;i++){
                bool hi = true;
             
            if (d[x][i]==-1) continue;
            int x1 = 0;
            for (int j = 0;j<5;j++){
                if (i>>j & 1) {
                    if (n4[j]==-1) {hi = false;break;}
                    x1+=n4[j];
                }
            }
            if (!hi) continue;
            if (ans==-1) ans = x1+d[x][i];
            else ans = min(ans,x1+d[x][i]);
        }
        cout<<ans<<"\n";

    }
    return 0;



}