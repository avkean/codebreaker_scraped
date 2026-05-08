#include <bits/stdc++.h>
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

    string s = "         ";
    for (int i = 0; i < 9; i++) cin >> s[i];

    unordered_map<string,int> dist;
    queue<pair<string,int>> bfs;
    dist[s] = 0;
    bfs.push(make_pair(s,0));

    int pairs[12][2] = {{0,1},{1,2},{3,4},{4,5},{6,7},{7,8},{0,3},{3,6},{1,4},{4,7},{2,5},{5,8}};
    while (!bfs.empty()) {
        string u = bfs.front().first;
        int w = bfs.front().second;
        bfs.pop();

        for (auto p: pairs) {
            string v = u;
            swap(v[p[0]], v[p[1]]);
            if (dist.find(v) == dist.end()) {
                dist[v] = w+1;
                bfs.push(make_pair(v,w+1));
            }
        }
    }
    cout << dist["123456789"];
}
