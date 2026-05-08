#include <bits/stdc++.h>
using namespace std;

using ll = long long;

static const int MAXN = 200000;
static const int LOG  = 18;

int N, D, H;
ll T;
vector<pair<int,int>> adj[MAXN+1];
int up[LOG][MAXN+1];
int depth[MAXN+1];
ll distToRoot[MAXN+1];

void dfs(int u, int p){
    up[0][u] = p;
    for(auto &e: adj[u]){
        int v = e.first, w = e.second;
        if(v==p) continue;
        depth[v] = depth[u]+1;
        distToRoot[v] = distToRoot[u]+w;
        dfs(v, u);
    }
}

int lca(int a, int b){
    if(depth[a]<depth[b]) swap(a,b);
    int diff = depth[a]-depth[b];
    for(int k=0; k<LOG; k++){
        if(diff & (1<<k))
            a = up[k][a];
    }
    if(a==b) return a;
    for(int k=LOG-1; k>=0; k--){
        if(up[k][a]!=up[k][b]){
            a = up[k][a];
            b = up[k][b];
        }
    }
    return up[0][a];
}

ll dist(int u, int v){
    int c = lca(u,v);
    return distToRoot[u] + distToRoot[v] - 2*distToRoot[c];
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> N >> T >> D >> H;
    for(int i=1;i<N;i++){
        int A,B; ll C;
        cin >> A >> B >> C;
        adj[A].emplace_back(B, C);
        adj[B].emplace_back(A, C);
    }

    vector<int> dest(D), hotels(H);
    for(int i=0;i<D;i++) cin >> dest[i];
    for(int i=0;i<H;i++) cin >> hotels[i];

    // root arbitrarily at 1
    depth[1] = 0;
    distToRoot[1] = 0;
    dfs(1, 1);

    // build binary lifting table
    for(int k=1;k<LOG;k++){
        for(int v=1;v<=N;v++){
            up[k][v] = up[k-1][ up[k-1][v] ];
        }
    }

    int bestCount = -1;
    vector<char> bestReach;
    int bestHotel = 0;

    vector<char> reach(D);
    for(int h: hotels){
        int cnt = 0;
        // check each destination
        for(int i=0;i<D;i++){
            ll d = dist(h, dest[i]);
            if (2*d <= T){
                reach[i] = 1;
                cnt++;
            } else {
                reach[i] = 0;
            }
        }
        if(cnt > bestCount){
            bestCount = cnt;
            bestReach = reach;
            bestHotel = h;
        }
        else if(cnt == bestCount && cnt>0){
            // tie-break by lex compare in rank order
            bool take=false, equal=true;
            for(int i=0;i<D;i++){
                if(reach[i] != bestReach[i]){
                    equal = false;
                    if(reach[i] > bestReach[i]) take = true;
                    break;
                }
            }
            if(equal){
                // still equal on ranks → smaller hotel index
                if(h < bestHotel) take = true;
            }
            if(take){
                bestReach = reach;
                bestHotel = h;
            }
        }
    }

    if(bestCount <= 0){
        cout << "0 0\n";
        return 0;
    }
    // output
    cout << bestCount << " " << bestHotel << "\n";
    // print destinations in rank order
    bool first = true;
    for(int i=0;i<D;i++){
        if(bestReach[i]){
            if(!first) cout << ' ';
            cout << dest[i];
            first = false;
        }
    }
    cout << "\n";
    return 0;
}
