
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
// #pragma GC optimize("O3,unroll-loops")
// #pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
// #pragma GC optimize("O3,unroll-loops")
// #pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")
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
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
int parent[300010];
int rnk[300010];

int find(int x) {
    if(parent[x] != x) parent[x] = find(parent[x]);
    return parent[x];
}

bool merge_set(int x, int y) {
    x = find(x); y = find(y); //leader of both sets
    if(x == y) return false; //cycle
    else {
        if(rnk[x] < rnk[y]) swap(x, y); //x is the larger set than y
        parent[y] = x;
        if(rnk[x] == rnk[y]) rnk[x]++;
        return true;
    }
    return true;
}






int solve() {
    int N, E; cin >> N >> E;
    int D[N]; REP(i, N) cin >> D[i]; vector<tuple<int, int, int>> edges;
    REP(i, N+1) {parent[i] = i; rnk[i] = 0;}
    REP(i, E) {int a,b,c; cin >> a>>b>>c; edges.emplace_back(a,b,c);}
    REP(i, N) edges.emplace_back(i, N, D[i]);
    sort(edges.begin(), edges.end(), [](const tuple<int, int, int> &a, const tuple<int, int, int> &b) {
        return get<2>(a) < get<2>(b);
    });
    int ans = 0;

    for(auto &i : edges) {
        if(merge_set(get<0>(i), get<1>(i))) {
            ans += get<2>(i);
        }
    }
    cout<<ans<<"\n";
    return 0;
}

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    solve();
    return 0;
}