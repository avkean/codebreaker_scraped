#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long T;
    int D, H;
    if(!(cin >> N >> T >> D >> H)) return 0;

    vector<vector<pair<int,int>>> adj(N+1);
    for(int i=0;i<N-1;i++){
        int A,B; int C;
        cin >> A >> B >> C;
        adj[A].push_back({B,C});
        adj[B].push_back({A,C});
    }

    vector<int> tourists(D);
    for(int i=0;i<D;i++) cin >> tourists[i];

    vector<int> hotels(H);
    for(int i=0;i<H;i++) cin >> hotels[i];

    // Preprocess: root at 1 (tree is connected)
    const int LOG = 20; // since N <= 2e5, 20 is safe
    vector<array<int, LOG>> up(N+1);
    vector<int> depth(N+1,0);
    vector<ll> distRoot(N+1,0);
    for(int i=1;i<=N;i++){
        for(int j=0;j<LOG;j++) up[i][j] = 0;
    }

    // iterative DFS/BFS to avoid recursion depth issues
    vector<int> st;
    st.reserve(N);
    st.push_back(1);
    vector<int> parent(N+1,0);
    parent[1] = 0;
    depth[1] = 0;
    distRoot[1] = 0;
    // BFS style using stack but ensure we visit all
    for(size_t idx=0; idx<st.size(); ++idx){
        int u = st[idx];
        for(auto &e : adj[u]){
            int v = e.first; int w = e.second;
            if(v == parent[u]) continue;
            parent[v] = u;
            depth[v] = depth[u] + 1;
            distRoot[v] = distRoot[u] + (ll)w;
            st.push_back(v);
        }
    }

    // fill up[.][0]
    for(int v=1; v<=N; ++v) up[v][0] = parent[v];

    // binary lifting table
    for(int k=1;k<LOG;k++){
        for(int v=1; v<=N; ++v){
            int mid = up[v][k-1];
            up[v][k] = (mid==0 ? 0 : up[mid][k-1]);
        }
    }

    auto lca = [&](int a, int b){
        if(depth[a] < depth[b]) swap(a,b);
        int diff = depth[a] - depth[b];
        for(int k=0;k<LOG;k++){
            if(diff & (1<<k)) a = up[a][k];
        }
        if(a == b) return a;
        for(int k=LOG-1;k>=0;k--){
            if(up[a][k] != up[b][k]){
                a = up[a][k];
                b = up[b][k];
            }
        }
        return up[a][0];
    };

    auto dist = [&](int a, int b)->ll{
        int c = lca(a,b);
        return distRoot[a] + distRoot[b] - 2*distRoot[c];
    };

    // Best tracking
    int bestCount = -1;
    int bestHotelNode = 0;
    vector<char> bestMask; // size D

    vector<char> curMask(D);
    for(int i=0;i<H;i++){
        int hnode = hotels[i];
        int cnt = 0;
        for(int j=0;j<D;j++){
            ll d = dist(hnode, tourists[j]);
            if(2*d <= T){
                curMask[j] = 1;
                cnt++;
            } else curMask[j] = 0;
        }
        bool take = false;
        if(cnt > bestCount){
            take = true;
        } else if(cnt == bestCount){
            if(bestCount == -1){
                take = true;
            } else {
                // lexicographic compare in tourist rank order
                bool decided = false;
                for(int k=0;k<D;k++){
                    if(curMask[k] != bestMask[k]){
                        if(curMask[k] > bestMask[k]) take = true;
                        decided = true;
                        break;
                    }
                }
                if(!decided){
                    // identical mask, choose lower-numbered hotel
                    if(hnode < bestHotelNode) take = true;
                }
            }
        }
        if(take){
            bestCount = cnt;
            bestHotelNode = hnode;
            bestMask = curMask;
        }
    }

    if(bestCount <= 0){
        cout << "0 0\n";
        return 0;
    }
    cout << bestCount << " " << bestHotelNode << "\n";
    bool first = true;
    for(int j=0;j<D;j++){
        if(bestMask[j]){
            if(!first) cout << ' ';
            cout << tourists[j];
            first = false;
        }
    }
    cout << "\n";
    return 0;
}