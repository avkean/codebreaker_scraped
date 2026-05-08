#include <iostream>
#include <cmath>
#include <algorithm>
#include <iterator>
#include <stack>
#include <queue>
#include <deque>
#include <cassert>
#include <bitset>
#include <numeric>
#include <set>
#include <map>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <string>
#include <list>
#include <cstring>
#include <utility>
#include <climits>


using namespace std;
using ll = long long;
int LLMAX = 1e18;



int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, E;
    cin >> N >> E;

    vector<vector<pair<int,int>>> adj (N+1);
    for (int i = 0; i < E; i++) {
        int a, b, c;
        cin>>a>>b>>c;
        adj[a].push_back({b,c});
        adj[b].push_back ({a,c});
    }




    priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<pair<int,int>>> pq;

    vector<ll> dist(N+1, LLMAX);

    dist[1] = 0;
    pq.emplace (0, 1);

    while (!pq.empty()) {
        auto [d,u] = pq.top();
        pq.pop();


        if (d > dist[u]) {
            continue;
        }
        if (u == N) {
            break;
        }

        for (auto &[v, w]: adj[u]) {
            ll newd = max (d, (ll)w);
            if (newd < dist[v]) {
                    dist [v] = newd;
                    pq.emplace(newd, v);

            }


        }

    }



    cout << dist[N];
}