#include <bits/stdc++.h>
#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
using namespace std;
#define int long long
#define ii pair<int,int>
#define vi vector<int>
#define vii vector<ii>
#define INF 102345678902345678

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    int k;
    cin >> k;

    int dist[k];
    fill(dist,dist+k,INF);
    priority_queue<ii,vii,greater<ii>> pq;
    for (int i = 1; i < 10; i++) {
        dist[i%k] = min(dist[i%k],i);
        pq.push(make_pair(i,i%k));
    }

    while (!pq.empty()) {
        int w = pq.top().first;
        int v = pq.top().second;
        pq.pop();

        if (dist[v] < w) continue;
        for (int i = 0; i < 10; i++) {
            int V = (v * 10 + i) % k;
            if (dist[V] > w+i) {
                dist[V] = w+i;
                pq.push(make_pair(w+i,V));
            }
        }
    }

    cout << dist[0];
}
