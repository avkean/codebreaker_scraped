#include <bits/stdc++.h>
#define debug(x) if(dbg) cout << #x << " is " << x << endl;
#define int long long 
const int MOD = 1e9 + 7;
using namespace std;
const int maxN = 5e5 + 5;
const int INF = 1e18;
const int beeg = 1e9;
bool dbg = false;
vector<int> adj[maxN];
int dist[maxN];

main(){
    int N, K;
    cin >> N >> K;
    int x, y, z;
    for(int i=0;i<N;i++){
        int A, B, C;
        cin >> A >> B >> C;
        debug(i)
        x = A;
        y = B;
        z = C;
        for(int j=A;j<=B;j++){
            if(j-C > 0 && j-C < maxN) adj[j].push_back(j-C);
        }
    }
    debug("hi")
    fill(dist, dist+maxN, INF);
    debug('wha')
    dist[K] = 0;
    queue<int> Q;
    Q.push(K);
    while(!Q.empty()){
        int k = Q.front();
        debug(k)
        Q.pop();
        for(auto v:adj[k]){
            if(dist[v] == INF){
                dist[v] = dist[k] + 1;
                Q.push(v);
            }
        }
    }
    int ans = INF;
    for(int j=max(x, z+1);j<=y;j++){
        ans = min(ans, dist[j]);
    }
    cout << (ans == INF ? -1 : ans + 1);
}   