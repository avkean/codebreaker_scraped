#include <bits/stdc++.h>
using namespace std;

#define int long long

vector<int> adjlist[100000];
vector<int> adjlist2[100000];
vector<int> adjlist3[100000];
int arr[100000];
int cost[100000];
int p[100000];
bitset<100000> visited;
bitset<100000> visited2;
bitset<100000> done;
int dp[100000];
stack<int> s;

void dfs(int x) {
    if (visited[x]) return;
    visited[x] = 1;
    for (auto i: adjlist[x]) dfs(i);
    s.push(x);
}

void dfs2(int x, int par) {
    if (done[x]) return;
    done[x] = 1;
    p[x] = par;
    cost[par] += arr[x];
    for (auto i: adjlist2[x]) dfs2(i, par);
}

int dfs3(int x) {
    if (visited2[x]) return dp[x];
    visited2[x] = 1;
    for (auto i: adjlist3[x]) {
        dp[x] = max(dp[x], dfs3(i));
    }
    return dp[x] += cost[x];
}

int32_t main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    int n, e;
    cin >> n >> e;
    for (int i = 0; i < n; i++) cin >> arr[i];
    for (int i = 0; i < e; i++) {
        int a, b;
        cin >> a >> b;
        adjlist[a].push_back(b);
        adjlist2[b].push_back(a);
    }
    for (int i = 0; i < n; i++) dfs(i);
    while (s.size()) {
        int x = s.top();
        s.pop();
        if (done[x]) continue;
        dfs2(x, x);
    }
    for (int i = 0; i < n; i++) {
        for (auto j: adjlist[i]) {
            if (p[i] != p[j]) adjlist3[p[i]].push_back(p[j]);
        }
    }
    cout << dfs3(p[0]);
}