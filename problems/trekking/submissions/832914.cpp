#include <bits/stdc++.h>
using namespace std;
#define int long long
#define pii pair<int,int>
#define f first
#define s second
#define pb push_back
#define eb emplace_back
#define _ mxn

const int inf=LLONG_MAX;
const int mxn=210;
int T[4]; //ground, water, grass, forest
int n, m, q;
int ui, vi, ci, rt;
string ti;
int dist[_], ans[_][_];
bool val[_][_];
vector<pair<int, pii>> adjl[_];
signed main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin>>n>>m>>q;
    cin>>T[0]>>T[1]>>T[2]>>T[3];
    for(int i=0;i<m;i++){
        cin>>ui>>vi>>ci>>ti;
        if(ti=="ground")rt=0;
        else if(ti=="water")rt=1;
        else if(ti=="grass")rt=2;
        else rt=3;
        adjl[ui].pb({vi, {ci, rt}});
        adjl[vi].pb({ui, {ci, rt}});
    }
    for(int i=0;i<_;i++)for(int j=0;j<_;j++)ans[i][j]=inf;
    for(int bm=0;bm<(1LL<<4);bm++){

        int sum=0;
        for(int i=0;i<4;i++)if(bm&(1LL<<i))sum+=T[i];

        for(int start=1;start<=n;start++){
            for(int i=0;i<_;i++)dist[i]=inf;
            priority_queue<pii, vector<pii>, greater<pii>> dijk;
            dist[start]=0;
            dijk.push({0, start});
            while(!dijk.empty()){
                int curdist=dijk.top().f, curnode=dijk.top().s; dijk.pop();
                for(auto [a, b]:adjl[curnode]){
                    if((bm&(1LL<<(b.s)))==false)continue;
                    if(dist[a]>(curdist+b.f)){
                        dist[a]=curdist+b.f;
                        dijk.push({dist[a], a});
                    }
                }
            }
            for(int i=1;i<=n;i++){
                //cout<<ans[start][i]<<' '<<dist[i]+sum<<'\n';
                if(dist[i]!=inf){
                    val[start][i]=true;
                    ans[start][i]=min(ans[start][i], dist[i]+sum);
                }
            }
        }
    }

    while(q--){
        cin>>ui>>vi;
        if(!val[ui][vi])cout<<"-1\n";
        else cout<<ans[ui][vi]<<'\n';
    }
}