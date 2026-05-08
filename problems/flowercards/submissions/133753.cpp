/*input
2 4
3
2 3
2 4
1 2
2
2 2
1 1
*/
#include<bits/stdc++.h>
using namespace std;
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
typedef tree<long long,null_type,less_equal<long long>,rb_tree_tag,tree_order_statistics_node_update> indexed_set;
//#pragma GCC target("avx2")
//order_of_key #of elements less than x
// find_by_order kth element
using ll=int;
using ld=long double;
using pii=pair<ll,int>;
#define f first
#define s second
#define pb push_back
#define REP(i,n) for(int i=0;i<n;i++)
#define REP1(i,n) for(ll i=1;i<=n;i++)
#define FILL(n,x) memset(n,x,sizeof(n))
#define ALL(_a) _a.begin(),_a.end()
#define sz(x) (int)x.size()
#define SORT_UNIQUE(c) (sort(c.begin(),c.end()),c.resize(distance(c.begin(),unique(c.begin(),c.end()))))
const ll maxn=1e5+5;
const ll maxlg=__lg(maxn)+2;
const ll INF64=4e18;
const int INF=0x3f3f3f3f;
const ll MOD=1e9+7;
const ld PI=acos(-1);
const ld eps=1e-6;
#define lowb(x) x&(-x)
#define MNTO(x,y) x=min(x,(__typeof__(x))y)
#define MXTO(x,y) x=max(x,(__typeof__(x))y)
template<typename T1,typename T2>
ostream& operator<<(ostream& out,pair<T1,T2> P){
    out<<P.f<<' '<<P.s;
    return out;
}
template<typename T>
ostream& operator<<(ostream& out,vector<T> V){
    REP(i,sz(V)) out<<V[i]+1<<((i!=sz(V)-1)?" ":"\n");
    return out;
}
ll mult(ll a,ll b){
    return a*b%MOD;
}
ll mypow(ll a,ll b){
    a%=MOD;
    if(a==0) return 0;
    if(b<=0) return 1;
    ll res=1LL;
    while(b){
        if(b&1) res=(res*a)%MOD;
        a=(a*a)%MOD;
        b>>=1;
    }
    return res;
}
struct Edge{
    int u,v;
    ll cap,flow=0;
    Edge(int u,int v,ll cap) : u(u),v(v),cap(cap) {}
};
struct Dinic{
    vector<Edge> edges;
    vector<vector<int>> v;
    vector<int> level,ptr;
    int n,m=0,s,t;
    int lim;
    Dinic(int n,int s,int t) : n(n),s(s),t(t){
        v.resize(n);
        level.resize(n);
        ptr.resize(n);
    }
    void add_edge(int u,int x,ll cap){
        v[u].pb(sz(edges));
        edges.emplace_back(u,x,cap);
        v[x].pb(sz(edges));
        edges.pb({x,u,0});
    }
    bool bfs(){
        queue<int> q;
        q.push(s);
        REP(i,n) level[i]=-1;
        level[s]=0;
        while(!q.empty()){
            int x=q.front();
            q.pop();
            for(auto i:v[x]){
                if(edges[i].cap-edges[i].flow<lim or level[edges[i].v]!=-1) continue;
                level[edges[i].v]=level[x]+1;
                q.push(edges[i].v);
            }
        }
        return level[t]!=-1;
    }
    bool dfs(int u,ll flow){
        if(flow==0) assert(false);
        if(u==t) return true;
        for(;ptr[u]<sz(v[u]);ptr[u]++){
            int id=v[u][ptr[u]];
            if(level[edges[id].v]!=level[u]+1 or edges[id].cap-edges[id].flow<flow) continue;
            ll f=dfs(edges[id].v,flow);
            if(f==0) continue;
            edges[id].flow+=flow;
            edges[id^1].flow-=flow;
            return true;
        }
        return false;
    }
    ll dinic(){
        ll flow=0;
        for(lim=(1<<30);lim>=1;){
            if(!bfs()){
                lim/=2;
                continue;
            }
            REP(i,n) ptr[i]=0;
            while(dfs(s,lim)) flow+=lim;
        }
        return flow;
    }
};
vector<pii> ed;
vector<int> g[maxn];
bool in[maxn];
int mch[maxn];
int main(){
    ios::sync_with_stdio(false),cin.tie(0);
    int m,c;
    cin>>m>>c;
    int n1;
    cin>>n1;
    REP(i,n1){
        int x,y;
        cin>>x>>y;
        --x,--y;
        ed.pb({i,x+n1});
        ed.pb({i,y+n1+m});
    }
    int n2;
    cin>>n2;
    REP(i,n2){
        int x,y;
        cin>>x>>y;
        --x,--y;
        ed.pb({x+n1,m+c+n1+i});
        ed.pb({y+n1+m,m+c+n1+i});
    }
    REP(i,n1) ed.pb({m+c+n2+n1,i});
    REP(i,n2) ed.pb({i+m+c+n1,m+c+n2+n1+1});
    Dinic dinic(m+c+n2+n1+2,m+c+n2+n1,m+c+n2+n1+1);
    for(auto x:ed){
        dinic.add_edge(x.f,x.s,1);
    }
    dinic.dinic();
    REP(i,n1){
        cout<<(dinic.level[i]==-1)<<'\n';
    }
}