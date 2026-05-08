#include <bits/stdc++.h>
using namespace std;

struct DSU {
    vector<int> p, sz;
    DSU(int n): p(n+1), sz(n+1, 1) {
        iota(p.begin(), p.end(), 0);
    }
    int find(int x){
        return p[x] == x ? x : p[x] = find(p[x]);
    }
    bool unite(int a, int b){
        a = find(a);
        b = find(b);
        if(a == b) return false;
        if(sz[a] < sz[b]) swap(a, b);
        p[b] = a;
        sz[a] += sz[b];
        return true;
    }
};

struct Edge {
    long long a, b, c;
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    int N, M;
    cin >> N >> M;

    vector<Edge> edges(M);
    for(auto &e : edges){
        cin >> e.a >> e.b >> e.c;
    }

    // Step 1: Find bottleneck using maximum spanning tree
    sort(edges.begin(), edges.end(),
         [](const Edge &x, const Edge &y){
             return x.c > y.c;
         });

    DSU dsu1(N);
    long long bottleneck = LLONG_MAX;
    int count1 = 0;

    for(const auto &e : edges){
        if(dsu1.unite(e.a, e.b)){
            count1++;
            bottleneck = e.c;  // last added -> smallest in max-ST
            if(count1 == N - 1) break;
        }
    }

    // Step 2: Build minimum cost MST using edges >= bottleneck
    vector<Edge> good;
    good.reserve(M);

    for(const auto &e : edges){
        if(e.c >= bottleneck){
            good.push_back(e);
        }
    }

    sort(good.begin(), good.end(),
         [](const Edge &x, const Edge &y){
             return x.c < y.c;
         });

    DSU dsu2(N);
    long long total = 0;
    int count2 = 0;

    for(const auto &e : good){
        if(dsu2.unite(e.a, e.b)){
            total += e.c;
            count2++;
            if(count2 == N - 1) break;
        }
    }

    cout << total << "\n";
    return 0;
}
