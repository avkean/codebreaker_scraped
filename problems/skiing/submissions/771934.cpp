// #pragma GC optimize("O3,unroll-loops")
// #pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
#include <iostream>
#include <algorithm>
#include <vector>
#include <utility>
#include <unordered_set>
#include <unordered_map>
#include <random>
#include <chrono>
#include <climits>
#include <queue>
#include <stack>
#include <string>
#include <cmath>
#include <map>
#include <set>
#include <deque>
#include <bitset>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <functional>
#include <numeric>
#include <cassert>
#include <cstring>
using namespace std;
#define int long long
#define maxn 100007
#define inf LLONG_MAX / 20
#define REP(i, n) for(int i = 0;i < n;i++)
#define pi pair<int, int>
#define vi vector<int>
#define fi first
#define se second
#define mp make_pair
#define input1() int t; cin >> t; while(t--) solve()
#define input2() solve()
#define mod 1000000007
int N, M;
int heights[200010];
int dist[200010];
int happiness[200010];



int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> N >> M; REP(i, N) cin >> heights[i];
    vector<vector<pi>> adjlist(N);
    REP(i, M) {
        int a, b; cin >> a >> b; a--; b--;
        if(heights[b] == heights[a]) {adjlist[a].push_back(mp(b, 0)); adjlist[b].push_back(mp(a, 0));}
        else if(heights[a] > heights[b]) {
            adjlist[a].push_back(mp(b, 0));
            adjlist[b].push_back(mp(a, heights[a] - heights[b]));
        }
        else if(heights[a] < heights[b]) {
            adjlist[b].push_back(mp(a, 0));
            adjlist[a].push_back(mp(b, heights[b] - heights[a]));
        }
    }
    REP(i, N) dist[i] = inf;
    dist[0] = 0;
    priority_queue<pi, vector<pi>, greater<pi>> pq;
    pq.push(mp(0, 0)); // cost node
    while(!pq.empty()) {
        auto it = pq.top(); pq.pop();
        if(dist[it.se] < it.fi) continue;
        for(auto [newnode, newcost] : adjlist[it.se]) {
            if(newcost + it.fi < dist[newnode]) {
                dist[newnode] = newcost + it.fi; pq.push(mp(newcost+it.fi, newnode));
            }
        }
    } //dist [i] sorted
    REP(i, N) happiness[i] = -inf;
    REP(i, N) happiness[i] = max(happiness[i], heights[0] - heights[i] - dist[i]);
    int ans = 0;
    REP(i, N) ans = max(ans, happiness[i]);
    cout << ans;


    
    return 0;
}   