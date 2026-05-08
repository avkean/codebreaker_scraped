//
//  main.cpp
//  idk
//
//  Created by Maximus Hartanto on 5/5/26.
//

#include <algorithm>
#include <array>
#include <bitset>
#include <cassert>
#include <chrono>
#include <climits>
#include <cmath>
#include <complex>
#include <cstring>
#include <functional>
#include <iomanip>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <random>
#include <set>
#include <vector>
using namespace std;
using i64 = long long;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n, m;
    cin >> n >> m;
    vector<vector<int>> adj(n);
    for (int i = 0, u, v; i < n - 1; i++){
        cin >> u >> v;
        u--, v--;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    vector<int> size(n), lvl(n, -1), cpar(n, -5), best(n, INT_MAX >> 2);
    vector<vector<int>> dist(19, vector<int>(n, INT_MAX >> 2));
    auto sz = [&](auto &&me, int u, int par) -> int{
        size[u] = 1;
        for (auto v : adj[u]){
            if (v == par || lvl[v] != -1){
                continue;
            }
            size[u] += me(me, v, u);
        }
        return size[u];
    };
    auto get_centroid = [&](auto &&me, int u, int par, int n) -> int {
        for (auto v : adj[u]){
            if (v == par || lvl[v] != -1){
                continue;
            }
            if (size[v] >= (n >> 1)){
                return me(me, v, u, n);
            }
        }
        return u;
    };
    auto get_dist = [&](auto &&me, int u, int par, int d, int c) -> void {
        dist[c][u] = d;
        for (auto v : adj[u]){
            if (v == par || lvl[v] != -1){
                continue;
            }
            me(me, v, u, d + 1, c);
        }
    };
    
    
    auto build = [&](auto &&me, int u, int par = -1, int c = 0) -> void{
        int size = sz(sz, u, u);
        int centroid = get_centroid(get_centroid, u, u, size);
        get_dist(get_dist, centroid, centroid, 0, c);
        cpar[centroid] = par;
        lvl[centroid] = c;
        for (auto v : adj[centroid]){
            if (lvl[v] != -1){
                continue;
            }
            me(me, v, centroid, c + 1);
        }
    };
    
    auto update = [&](auto &&me, int u, int tgt) -> void{
        best[u] = min(best[u], dist[lvl[u]][tgt]);
        if (cpar[u] == -1){
            return;
        }
        me(me, cpar[u], tgt);
    };
    auto query = [&](auto &&me, int u, int qry) -> int{
        int mine = best[u] + dist[lvl[u]][qry];
        if (cpar[u] == -1){
            return mine;
        }
        return min(mine, me(me, cpar[u], qry));
    };
    build(build, 0, -1, 0);
    update(update, 0, 0);
    for (int i = 0, a, b; i < m; i++){
        cin >> a >> b;
        b--;
        if (a == 1){
            update(update, b, b);
        }
        else{
            cout << query(query, b, b) << '\n';
        }
    }
}
