#include <bits/stdc++.h>

using namespace std;
typedef pair<int,int> pii;
#define mp(x, y) make_pair(x, y)

inline int find_entry(vector<int> &v, int s) {
    return lower_bound(v.begin(), v.end(), s) - v.begin();
}

void test() {
    int f, e;
    cin >> f >> e;
    int r[e], m[e];
    for (int i = 0; i < e; i++) cin >> r[i] >> m[i];

    vector<int> nodef;
    nodef.push_back(0);
    nodef.push_back(f-1);
    for (int i = 0; i < e; i++) {
        if (r[i] == m[i]) r[i] = 0;
        for (int j = r[i]; j < f; j += m[i]) nodef.push_back(j);
    }

    sort(nodef.begin(), nodef.end());

    vector<int> node;
    node.push_back(0);
    for (int i : nodef) {
        if (node.back() != i) node.push_back(i);
    }

    vector<vector<pii>> edge(node.size());
    for (int i = 0; i < e; i++) {
        for (int j = r[i]; j < f-m[i]; j += m[i]) {
            edge[find_entry(node, j)].emplace_back(j+m[i], 0);
            edge[find_entry(node, j+m[i])].emplace_back(j, 0);
        }
    }

    for (auto it2 = node.begin(), it1 = it2++; it2 != node.end(); it1 = it2++) {
        int u = *it1, v = *it2;
        edge[find_entry(node, u)].emplace_back(v, v-u);
        edge[find_entry(node, v)].emplace_back(u, v-u);
    }

    vector<int> weight(node.size(), (int)2e9);
    bool visited[node.size()] = {false};

    weight[0] = 0;
    priority_queue<pii> bfs_q;
    bfs_q.emplace(0, 0);
    while (!bfs_q.empty()) {
        int u = bfs_q.top().second;
        bfs_q.pop();
        int eu = find_entry(node, u);
        if (visited[eu]) continue;
        visited[eu] = true;

        for (pii vw : edge[eu]) {
            int v = vw.first, w= vw.second;
            int ev = find_entry(node, v);
            if (weight[eu] + w < weight[ev]) {
                weight[ev] = weight[eu] + w;
                bfs_q.emplace(-weight[ev], v);
            }
        }
    }

    int ans = 0, nd = 0;
    for (auto it2 = node.begin(), it1 = it2++; it2 != node.end(); it1 = it2++) {
        int u = *it1, v = *it2, wu = weight[it1-node.begin()], wv = weight[it2-node.begin()];
        int k = (v+u+wv-wu)/2;
        int val;
        if (k < u) val = wu;
        else if (k > v) val = wv;
        else val = min(k-u+wu, v-k+wv);
        if (val > ans) {
            ans = val;
            nd = k;
        }
    }

    cout << ans << " " << nd << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;
    while (t--) test();

    return 0;
}
