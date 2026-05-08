#include <bits/stdc++.h>
#define int long long 
#define debug(x) if(1) cout << #x << " is " << x << endl;
const int MOD = 1e9 + 7;
using namespace std;
const int maxN = 1e5 + 5;
const int INF = 1e18;
main(){
    int N, E;
    cin >> N >> E;
    int dist[N+5][N+5];
    memset(dist, 1, sizeof(dist));
    for(int i=1;i<=N;i++) dist[i][i] = 0;
    for(int i=0;i<E;i++){
        int x, y, c;
        cin >> x >> y >> c;
        dist[x][y] = min(dist[x][y], c);
        dist[y][x] = min(dist[y][x], c);
    }
    for(int i=1;i<=N;i++){
        for(int j=1;j<=N;j++){
            for(int k=1;k<=N;k++){
                dist[j][k] = min(dist[j][k], dist[j][i] + dist[i][k]);
            }
        }
    }

    int nodes[] = {1, 2, 3, 4};
    int ans = INF;
    do{
        for(int j=1;j<=N;j++){
            for(int k=1;k<=N;k++){
                int cur = dist[j][nodes[1]];
                cur += dist[k][nodes[2]];
                cur += dist[j][k];
                cur += dist[nodes[0]][j];
                cur += dist[nodes[3]][k];
                ans = min(ans, cur);
            }
        }
    }
    while(next_permutation(nodes, nodes+4));
    cout << ans;
}