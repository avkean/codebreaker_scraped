#include<bits/stdc++.h>

using namespace std;
const int mo=1000000007;
int n,m;
long long X;
struct edge{
    int u,v;
    int val;
}e[2005];
bool cmp(edge x,edge y){
    return x.val<y.val;
}
int fa[2005];
int Find(int x){
    return (fa[x]!=x?(fa[x]=Find(fa[x])):x);
}
vector<pair<int,int> >son[2005];
long long ans;
int lans;
int f[2005][12],ma[2005][12];
int dep[2005];
bool pd[2005];
int pw[2005];
void dfs(int u,int Fa){
    f[u][0]=Fa;dep[u]=dep[Fa]+1;
    for(int i=1;i<=10;i++){
        if(f[f[u][i-1]][i-1]){
            f[u][i]=f[f[u][i-1]][i-1];
            ma[u][i]=max(ma[u][i-1],ma[f[u][i-1]][i-1]);
        }
    }
    for(int i=0;i<son[u].size();i++){
        int v=son[u][i].first,w=son[u][i].second;
        if(v==Fa)continue;
        ma[v][0]=w;
        dfs(v,u);
    }
}
int calc(int u,int v){
    if(dep[u]<dep[v])swap(u,v);
    int maxn=0;
    for(int i=10;i>=0;i--){
        if(dep[u]-(1<<i)>=dep[v]){
            maxn=max(maxn,ma[u][i]);
            u=f[u][i];
        }
    }
    if(u==v)return maxn;
    for(int i=10;i>=0;i--){
        if(f[u][i]!=f[v][i]){
            maxn=max({maxn,ma[u][i],ma[v][i]});
            u=f[u][i],v=f[v][i];
        }
    }
    maxn=max({maxn,ma[u][0],ma[v][0]});
    return maxn;
}
int add(int x,int y){
    return (x+y>=mo?x+y-mo:x+y);
}
int main(){
    scanf("%d%d%lld",&n,&m,&X);
    pw[0]=1;
    for(int i=1;i<=m;i++)pw[i]=add(pw[i-1],pw[i-1]);
    for(int i=1;i<=m;i++)
        scanf("%d%d%d",&e[i].u,&e[i].v,&e[i].val);
    sort(e+1,e+1+m,cmp);
    for(int i=1;i<=n;i++)fa[i]=i;
    for(int i=1;i<=m;i++){
        int u=Find(e[i].u),v=Find(e[i].v);
        if(u!=v){
            pd[i]=true;
            fa[v]=u;
            ans+=e[i].val;
            son[e[i].u].push_back(make_pair(e[i].v,e[i].val));
            son[e[i].v].push_back(make_pair(e[i].u,e[i].val));
        }
    }
    dfs(1,0);
    if(ans>X){
        puts("0");
        return 0;
    }
    if(ans==X)lans=add(lans,1ll*add(pw[n-1],mo-2)*pw[m-n+1]%mo);
    int cnt,cnt1;
    cnt=cnt1=0;
    for(int i=1;i<=m;i++){
        if(!pd[i]){
            long long now=ans-calc(e[i].u,e[i].v)+e[i].val;
            if(now<X)cnt++;
            if(now==X)cnt1++;
        }
    }
    lans=add(lans,2ll*(pw[cnt1]-1)*pw[m-n+1-cnt-cnt1]%mo);
    printf("%d\n",lans);
    return 0;
}