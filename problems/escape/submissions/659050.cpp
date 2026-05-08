#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll INF = (1LL<<62);

struct Edge{int to; int w;};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N,E,K;
    if(!(cin>>N>>E>>K)) return 0;
    vector<vector<Edge>> g(N+1);
    for(int i=0;i<E;i++){
        int a,b,c; cin>>a>>b>>c;
        g[a].push_back({b,c});
        g[b].push_back({a,c});
    }

    vector<int> keyCell(K), lockCell(K);
    vector<int> lockIdx(N+1,-1), keyIdx(N+1,-1);
    for(int i=0;i<K;i++){
        cin>>keyCell[i]>>lockCell[i];
        keyIdx[keyCell[i]]=i;
        lockIdx[lockCell[i]]=i;
    }

    /*  ---- build list of special vertices ---- */
    vector<int> term;                  // id -> vertex
    term.push_back(1);                 // 0 start
    term.push_back(N);                 // 1 exit
    for(int x:keyCell) term.push_back(x);      // 2 .. K+1  key cells
    for(int x:lockCell) term.push_back(x);     // K+2 .. 2K+1 locked cells
    int T = term.size();

    vector<int> termKey(T,-1), termLock(T,-1); // helper maps
    for(int i=0;i<K;i++){
        termKey[2+i]=i;
        termLock[2+K+i]=i;
    }

    /*  ---- pre‑compute W with T Dijkstras ---- */
    vector<vector<ll>> W(T, vector<ll>(T, INF));

    vector<ll> dist(N+1);
    using Pair = pair<ll,int>;

    for(int id=0; id<T; id++){
        fill(dist.begin(), dist.end(), INF);
        int s = term[id];
        priority_queue<Pair, vector<Pair>, greater<Pair>> pq;
        dist[s]=0; pq.push({0,s});
        while(!pq.empty()){
            auto [d,u]=pq.top(); pq.pop();
            if(d!=dist[u]) continue;
            bool uLocked = (lockIdx[u]!=-1);
            if(uLocked && u!=s) continue;     // don't expand via other locks
            for(auto [v,w]: g[u]){
                ll nd = d + w;
                if(nd < dist[v]){
                    dist[v]=nd;
                    pq.push({nd,v});
                }
            }
        }
        for(int j=0;j<T;j++){
            W[id][j]=dist[term[j]];
        }
    }

    /*  ---- Dijkstra in (mask , pos) space ---- */
    int FULL = 1<<K;
    vector<vector<ll>> d(FULL, vector<ll>(T, INF));
    using State = tuple<ll,int,int>;        // dist, mask, pos
    priority_queue<State, vector<State>, greater<State>> pq;
    d[0][0]=0;
    pq.push({0,0,0});

    auto relax=[&](ll nd,int nm,int np){
        if(nd < d[nm][np]){
            d[nm][np]=nd;
            pq.push({nd,nm,np});
        }
    };

    ll answer = -1;
    while(!pq.empty()){
        auto [cur, mask, pos] = pq.top(); pq.pop();
        if(cur!=d[mask][pos]) continue;
        if(pos==1){ answer = cur; break; }          // reached exit
        for(int nxt=0; nxt<T; nxt++){
            if(nxt==pos) continue;
            ll w = W[pos][nxt];
            if(w==INF) continue;
            int nmask = mask;
            /* entering key cell ? */
            if(termKey[nxt]!=-1){
                nmask |= (1<<termKey[nxt]);
            }
            /* entering locked cell ? */
            if(termLock[nxt]!=-1){
                int idx = termLock[nxt];
                if(!(mask & (1<<idx))) continue;    // key not owned
            }
            relax(cur + w, nmask, nxt);
        }
    }
    cout<<answer<<"\n";
    return 0;
}
