#include<bits/stdc++.h>
#define ll long long
#define inf (1<<30)
#define INF (1ll<<60)
#define pb push_back
#define pii pair<int,int>
#define fi first
#define se second
#define mkp make_pair
#define pll pair<ll,ll>
#define rep(i,j,k) for(int i=(j);i<=(k);i++)
#define per(i,j,k) for(int i=(j);i>=(k);i--)
using namespace std;
const int MAXN=1e6+10;
const int MAXM=300010;
vector<int> used[MAXN],e[MAXM];
map<int,int> mp[MAXN][2];//mp[x][0/1][t] 表示点 (x,t,0/1) 的编号
bitset<10010> dp[MAXM],tmp;
int tot=0,deg[MAXM];
void sprd(){
    queue<int> q;
    rep(i,1,tot) for(int s:e[i]) deg[s]++;
    rep(i,1,tot) if(!deg[i]) q.push(i);
    while(!q.empty()){
        int x=q.front();q.pop();
        for(int s:e[x]){
            dp[s]|=dp[x];
            if(--deg[s]==0) q.push(s);
        }
    }
}//直接拓扑一下
struct Query{
    int c,t,x,y;
    void input(){
        cin>>c>>t>>x>>y;
        used[x].pb(t);//可以加上 used[y].pb(t);
    }
}q[MAXN];
int ans[MAXN];
int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int T,n,m;
    cin>>T>>n>>m;
    rep(i,1,m) q[i].input();
    rep(i,1,n) used[i].pb(T+1),sort(used[i].begin(),used[i].end()),
    used[i].erase(unique(used[i].begin(),used[i].end()),used[i].end());
    rep(i,1,n){
        for(int t:used[i]) mp[i][0][t]=++tot,mp[i][1][t]=++tot;
        rep(j,0,(int)used[i].size()-1){
            if(j) e[mp[i][1][used[i][j-1]]].pb(mp[i][1][used[i][j]]);
            if(j<(int)used[i].size()-1)
                e[mp[i][0][used[i][j+1]]].pb(mp[i][0][used[i][j]]);
        }
    }
    rep(i,1,m){
        if(q[i].c==0){
            int v=upper_bound(used[q[i].y].begin(),used[q[i].y].end(),q[i].t)-used[q[i].y].begin();
            int to=used[q[i].y][v];
            e[mp[q[i].y][0][to]].pb(mp[q[i].x][0][q[i].t]);
            e[mp[q[i].x][1][q[i].t]].pb(mp[q[i].y][1][to]);
//          cerr<<mp[q[i].y][0][to]<<' '<<mp[q[i].x][0][q[i].t]<<'\n';
//          cerr<<mp[q[i].x][1][q[i].t]<<' '<<mp[q[i].y][1][to]<<'\n';
        }else{
            int v=lower_bound(used[q[i].y].begin(),used[q[i].y].end(),q[i].t)-used[q[i].y].begin();
            int to=used[q[i].y][v];
            e[mp[q[i].y][0][to]].pb(mp[q[i].x][1][q[i].t]);
            e[mp[q[i].x][0][q[i].t]].pb(mp[q[i].y][1][to]);
//          cerr<<mp[q[i].y][0][to]<<' '<<mp[q[i].x][1][q[i].t]<<'\n';
//          cerr<<mp[q[i].x][0][q[i].t]<<' '<<mp[q[i].y][1][to]<<'\n';
        }
    }
    rep(i,1,n) ans[i]=n-1;
    for(int l=1,r;l<=n;){
        r=min(l+9999,n);
        rep(i,1,tot) dp[i].reset();
        rep(i,l,r) dp[mp[i][0][T+1]][i-l+1]=1;
        sprd();tmp.reset();
        rep(i,l,r) if(dp[mp[i][1][T+1]][i-l+1]) ans[i]=0,tmp[i-l+1]=1;
        rep(i,1,n) dp[mp[i][1][T+1]]|=tmp;//这里，如果一个点必然死，要记得加上贡献，因为有可能没有跑到
        rep(i,1,n) if(ans[i]) ans[i]-=dp[mp[i][1][T+1]].count();
        l=r+1;
    }
    rep(i,1,n) cout<<ans[i]<<' ';
    return 0;
}