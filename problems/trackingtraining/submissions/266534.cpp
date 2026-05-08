// Why are connectivity codes so short lol
// Like
// I can still make this 69 lines
// And I will do so
// Also obviously
// Complex numbers are better than pears
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define re real()
#define im imag()
#define mp make_pair
#define pb push_back
#define LL_MAX LONG_LONG_MAX
#define LL_MIN LONG_LONG_MIN
#define speed ios_base::sync_with_stdio(false); cin.tie(0)
#define stMx(a,b) a = max(a,b)
#define stMn(a,b) a = min(a,b)
typedef complex<int> ii;
typedef vector<int> vi;
typedef set<int> si;
typedef vector<ii> vii;
typedef set<ii> sii;
#define REP(i, a, b) for(int i = a; i < b; i++)
#define MAXN 500069
stack<int> s;
bool visited[MAXN];
vii adj[MAXN],adj_rev[MAXN];
int scc[MAXN], val[MAXN], dst[MAXN];
void dfs(int x) {
    if(visited[x]) return;
    visited[x] = 1;
    for(auto i:adj[x])dfs(i.re);
    s.push(x);
}
void dfs2(int x, int sccV) {
    if(visited[x]) return;
    visited[x] = 1;
    scc[x]=sccV;
    for(auto i:adj_rev[x])dfs2(i.re,sccV);
}
void dfs_scc(int x, int sccV) {
    visited[x] = 1;
    for(auto i:adj[x]) if(scc[i.re]==sccV) {
        if(visited[i.re]) val[sccV]=__gcd(val[sccV],dst[x]-dst[i.re]+i.im);
        else {
            dst[i.re]=dst[x]+i.im;
            dfs_scc(i.re, sccV);
        }
    }
}
int32_t main() {
    speed;
    int N, M, A, B, C; cin >> N >> M;
    REP(i,0,M) {
        cin>>A>>B>>C;
        adj[A].pb(ii(B,C));
        adj_rev[B].pb(ii(A,C));
    }
    REP(i,1,N+1) dfs(i);
    REP(i,1,N+1) visited[i]=false;
    while(!s.empty()) {
        int x = s.top(); s.pop();
        if(!visited[x]) dfs2(x,x);
    }
    REP(i,1,N+1) visited[i]=false;
    REP(i,1,N+1) if(scc[i]==i) dfs_scc(i,i);
    REP(i,1,N+1) cout << ((val[scc[i]])?abs(val[scc[i]]):-1) << "\n";
}