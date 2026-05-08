#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp> 
#include <ext/pb_ds/tree_policy.hpp> 

using namespace std;
using namespace __gnu_pbds;

#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#define ll long long
#define ull unsigned long long
#define ld long double
#define pll pair<ll, ll>
#define pii pair<int, int>
#define coutpair(p) cout << p.first << " " << p.second << "|"

template<class T> using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;
template<class T> using ordered_multiset = tree<T, null_type, less_equal<T>, rb_tree_tag, tree_order_statistics_node_update>;

ll n, s;
vector<pll> adj[1000005];
ll dist[1000005];
void dijkstra(int st){
    priority_queue<pll, vector<pll>, greater<pll>> pq;
    for (int i=0; i<=n; i++) dist[i] = LLONG_MAX;
    dist[st] = 0;

    pq.push({0, st});
    while (!pq.empty()){
        ll dst = pq.top().first, cur = pq.top().second;
        pq.pop();
        if (dist[cur] < dst) continue; //distance is finalized
        for (auto [w, x]: adj[cur]){
            if (dist[x] > dist[cur]+w){
                dist[x] = dist[cur]+w;
                pq.push({dist[x], x});
            }
        }
    }
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    cin >> n >> s;
    pll sn[s];
    for (int i=0; i<s; i++) cin >> sn[i].first >> sn[i].second;
    sort(sn, sn+s);

    int ptr = 0;
    for (int i=1; i<=n; i++){
        auto [a, b] = sn[ptr];
        if (a == i && ptr < s) adj[i].push_back({0, b}), ptr++;
        else{
            for (int x=1; x<=6; x++) adj[i].push_back({1, i+x});
        }
    }

    dijkstra(1);

    if (dist[n] == LLONG_MAX) cout << -1;
    else cout << dist[n];
    
    return 0;
}