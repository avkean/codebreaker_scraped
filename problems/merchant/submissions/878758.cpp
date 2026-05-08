// #pragma GC optimize("03,unroll-loops")
// #pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define maxn 300007
#define inf LLONG_MAX/20
#define pi pair<int, int>
#define mp make_pair
#define input1() int t; cin >> t; while(t--) solve()
#define input2() solve()
#define mod 1000000007
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

/*
we have to maximize efficiency = earned/time
this basically means that:
for every bsearch attempt:
- we just see if there exists a cycle from 1 and back that (path's profit/time)/ total path >= mid
from this idea, we basically transform every edge in the graph to earned/time - x * t
then we check in the graph if there exists a positive cycle from 1 and back
we basically reverse the calculation of the new graph, so that now we check if the shortest path is negative
if it's negative then it means positive cycle when not reversed and vice versa
*/

int n, m, K;
int b[107][1007], s[107][1007];
int graph[107][107];
int profit[107][107];
int g1[107][107];

bool check(int mid) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            g1[i][j] = mid * min(graph[i][j], inf / mid) - profit[i][j];
        }
    }
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                g1[i][j] = min(g1[i][j], g1[i][k] + g1[k][j]);
            }
        }
    }
    for (int i = 0; i < n; i++) {
        if (g1[i][i] <= 0) {
            return true;
        }
    }
    return false;
}

void solve() {
    cin >> n >> m >> K;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            graph[i][j] = inf;
        }
        for (int j = 0; j < K; j++) {
            cin >> b[i][j] >> s[i][j];
        }
    }
    for (int i = 0, u, v, w; i < m; i++) {
        cin >> u >> v >> w;
        u--;
        v--;
        graph[u][v] = w;
    }
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                graph[i][j] = min(graph[i][j], graph[i][k] + graph[k][j]);
            }
        }
    }
    for (int u = 0; u < n; u++) {
        for (int v = 0; v < n; v++) {
            for (int i = 0; i < K; i++) {
                if (s[v][i] == -1 || b[u][i] == -1) continue;
                profit[u][v] = max(profit[u][v], s[v][i] - b[u][i]);
            }
        }
    }
    int l = 1, r = 1e9;
    int ans = 1;
    while (l <= r) {
        int mid = (l + r) / 2;
        if (check(mid)) {
            ans = mid;
            l = mid + 1;
        } else {
            r = mid - 1;
        }
    }
    cout << r;
}

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    input2();
    return 0;
}