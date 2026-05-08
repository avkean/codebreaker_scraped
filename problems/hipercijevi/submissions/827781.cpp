#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    int N, K, M;
    cin >> N >> K >> M;
    vector<int> A[N];
    vector<int> B[M];
    int t;
    for(int i = 0; i < M; i++){
        for(int j = 0; j < K; j++){
            cin >> t;
            A[t-1].push_back(i);
            B[i].push_back(t-1);
        }
    }
    int dist[N];
    int distT[M];
    memset(dist, -1, sizeof(dist));
    memset(distT, -1, sizeof(distT));
    dist[0] = 0;
    queue<pair<int, int>> Q;
    Q.push({0, 0});
    while(!Q.empty()){
        pair<int, int> T = Q.front();
        if (T.second == 0){
            for(int i = 0; i < A[T.first].size(); i++){
                if (distT[A[T.first][i]] == -1){
                    distT[A[T.first][i]] = dist[T.first] + 1;
                    Q.push({A[T.first][i], 1});
                }
            }
        } else {
            for(int i = 0; i < B[T.first].size(); i++){
                if (dist[B[T.first][i]] == -1){
                    dist[B[T.first][i]] = distT[T.first] + 1;
                    Q.push({B[T.first][i], 0});
                }
            }
        }
        Q.pop();
    }
    if (dist[N-1] == -1) cout << -1;
    else cout << (dist[N-1]/2) + 1;

}
