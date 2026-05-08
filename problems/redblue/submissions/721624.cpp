#include <bits/stdc++.h>
#define endl '\n'
#define int long long
#define fi first
#define se second
#define pb push_back
#define ii pair<int, int>
using namespace std;

const int maxn = 2005;
struct dsu{
    vector<int> pset;
    dsu(int n){
        pset.assign(n, -1);
    }
    
    int findSet(int u){
        return ((pset[u] == -1) ? u : pset[u] = findSet(pset[u]));
    }

    bool sameSet(int u, int v){
        return findSet(u) == findSet(v);
    }

    void unionSet(int u, int v){
        int ru = findSet(u);
        int rv = findSet(v);
        if (ru != rv){
            pset[ru] = rv;
        }
    }
};
 
signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    int v, e;
    cin >> v >> e;
    vector<pair<ii, ii>> edges(e + 5);
    for (int i = 0; i < e; i++){
        cin >> edges[i].fi.fi >> edges[i].fi.se >> edges[i].se.fi;
        edges[i].se.se = i;
    }

    if (v % 2 == 0){
        cout << "NO";
        return 0;
    }

    vector<pair<ii, ii>> temp_edge, non_tree;
    dsu temp_set(v+5);
    for (int i = 0; i < e; i++){
        if (temp_edge.size() == v - 1){
            non_tree.push_back(edges[i]);
            continue;
        }
        int u = edges[i].fi.fi, v = edges[i].fi.se;
        if (!temp_set.sameSet(u, v)){
            temp_edge.push_back(edges[i]);
            temp_set.unionSet(u, v);
        }
        else{
            non_tree.push_back(edges[i]);
        }
    }
    if (temp_edge.size() != v - 1){
        cout << "NO";
        return 0;
    }
    
    int num[2] = {0, 0};
    for (auto ed: temp_edge){
        if (ed.se.fi == 0) num[0]++;
        else num[1]++;
    }

    int excess = (num[0] > num[1] ? 0 : 1);
    int need = 1 - excess;
    int ops = (abs(num[0] - num[1]))/2;

    for (int i = 0; i < temp_edge.size() && ops > 0; i++) {
        if (temp_edge[i].se.fi == need) continue;

        dsu remove_edge(v + 5);
        for (int j = 0; j < temp_edge.size(); j++) {
            if (i == j) continue;
            remove_edge.unionSet(temp_edge[j].fi.fi, temp_edge[j].fi.se);
        }

        for (int k = 0; k < non_tree.size(); k++) {
            auto &sw = non_tree[k];
            if (sw.se.fi == excess) continue;
            if (!remove_edge.sameSet(sw.fi.fi, sw.fi.se)) {
                swap(temp_edge[i], non_tree[k]);
                ops--;
                break;
            }
        }
    }
    if (ops == 0){
        cout << "YES\n";
        for (auto ed: temp_edge){
            cout << ed.se.se << ' ';
        }
    }
    else cout << "NO";
}
