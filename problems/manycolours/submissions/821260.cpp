#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
// #pragma GCC optimize("Ofast")
// #pragma GCC target("avx,avx2,fma")
// //#pragma GCC optimization ("O2")
// #pragma GCC optimization ("unroll-loops")
using namespace std;
using namespace __gnu_pbds;

typedef tree<pair<int, int>, null_type, less<pair<int, int>>, rb_tree_tag, tree_order_statistics_node_update> ordered_set;

#define int long long
#define ld long double
#define ull unsigned long long
#define mp make_pair
#define INF 1000000000000000LL
#define MOD 10000007
#define MOD_PHI 9988440

typedef pair<int, int> pi;
typedef pair<pi, pi> pipi;
typedef pair<int, pipi> ipipi;
typedef pair<int, pi> ipi;
typedef pair<pi, int> pii;
typedef pair<int, char> pic;
typedef pair<pic, int> spec;

int twok[100005][20];
int dist[100005];
int col[100005];
int depth[100005];
int pre[100005];
vector<pii> adj[100005];
vector<ipi> col_events[100005];
vector<int> pref_sum[100005];
vector<int> pref_num[100005];

int cnt = 1;
void dfs1(int x, int p){
    pre[x] = cnt;
    for(int k = 0; k < 19; ++k){
        if(twok[x][k] == -1) break;
        twok[x][k+1] = twok[twok[x][k]][k];
    }
    for(pii it: adj[x]){
        if(it.first.first == p) continue;
        twok[it.first.first][0] = x;
        depth[it.first.first] = depth[x]+1;
        dist[it.first.first] = dist[x] + it.first.second;
        cnt++;
        col_events[it.second].push_back(mp(cnt, mp(it.first.second, 1)));
        dfs1(it.first.first, x);
        col_events[it.second].push_back(mp(cnt, mp(-it.first.second, -1)));
    }
    cnt++;
}

int kpar(int x, int k){
    for(int j = 0; j<20; j++){
        if(x == 1) break;
        if(k&(1<<j)) x = twok[x][j];
    }
    return x;
}

int lca(int a, int b){
    if(depth[a] < depth[b]) swap(a, b);
    a = kpar(a, depth[a] - depth[b]);
    if(a == b) return a;
    for(int k=19; k >= 0; k--){
        if(twok[a][k] != twok[b][k]){
            a = twok[a][k];
            b = twok[b][k];
        }
    }
    return twok[a][0];
}

pi col_info(int x, int w){
    //cout << "Search: " << x << " " << w << " " << pre[w] << endl;
    //cout << "Test " << x << endl;
    // for(ipi dd: col_events[x]){
    //     cout << dd.first << " " << dd.second.first << " " << dd.second.second << endl;
    // }
    int it = upper_bound(col_events[x].begin(), col_events[x].end(), mp(pre[w], mp(INF, INF)))-col_events[x].begin();
    it--;
    //cout << "IND: " << it << endl;
    //cout << "D: " << x << " " << it << " " << w << " " << pref_sum[x][it] << " " << pref_num[x][it] << endl;
    return mp(pref_sum[x][it], pref_num[x][it]);
}

void solve(){
    int n, q;
    cin >> n >> q;
    for(int i = 1; i <= n-1; i++){
        int a, b, c, d;
        cin >> a >> b >> c >> d;
        adj[a].push_back(mp(mp(b, d), c));
        adj[b].push_back(mp(mp(a, d), c));
        col_events[i].push_back(mp(-1, mp(0, 0)));
    }

    depth[1] = 0;
    dist[1] = 0;
    dfs1(1, 1);

    for(int i = 1; i <= n-1; i++){
        pref_sum[i].push_back(0);
        pref_num[i].push_back(0);
        //cout << "COLOR " << i << endl;
        bool enc = false;
        for(ipi it: col_events[i]){
            //cout << it.first << " " << it.second.first << " " << it.second.second << endl;
            if(not enc){
                enc = true;
                continue;
            }
            pref_sum[i].push_back(pref_sum[i].back()+it.second.first);
            pref_num[i].push_back(pref_num[i].back()+it.second.second);
        }
    }

    // for(int i = 1; i <= n-1; i++){
    //     cout << "COLOR " << i << endl;
    //     for(int j = 0; j < pref_sum[i].size(); j++){
    //         cout << j << " " << pref_sum[i][j] << " " << pref_num[i][j] << " " << endl;
    //     }
    // }

    while(q--){
        int x, y, u, v;
        cin >> x >> y >> u >> v;
        int w = lca(u, v);
        int ans = dist[u] + dist[v] - 2*dist[w];
        
        pi u_info = col_info(x, u);
        pi v_info = col_info(x, v);
        pi w_info = col_info(x, w);

        //20+ min

        //cout << u_info.first << " " << u_info.second << " " << v_info.first << " " << v_info.second << " " << w_info.first << " " << w_info.second << endl;
        ans -= u_info.first;
        ans += u_info.second*y;
        ans -= v_info.first;
        ans += v_info.second*y;
        ans += 2*w_info.first;
        ans -= 2*w_info.second*y;

        cout << ans << '\n';
    }
}

signed main(){

    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    int tc;
    //cin >> tc;
    //int cnt = 1;
    tc = 1;
    
    //int ans = 0;

    
    while (tc--)
    {
        solve();
    }
    //cout << ans << '\n';
}