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
mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
int N,M; 
pi dir[4] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
pi start;
char grid[1000+1][1000+1];
int cmp[1001][1001];
int sizee[1001];

void bfs(int x, int y, int comp_id) {
    queue<pi> q; q.push(mp(x,y));
    cmp[x][y] = comp_id; sizee[comp_id] = 1;
    while(!q.empty()) {
        auto it = q.front(); q.pop();
        for(auto i : dir){ 
            int nx = it.fi + i.fi; int ny = it.se + i.se;
            if(nx >= 0 && nx < N && ny >= 0 && ny < M && grid[nx][ny] == '.' && cmp[nx][ny] == -1) {
                cmp[nx][ny] = comp_id;
                sizee[comp_id]++; q.push(mp(nx, ny));
            }
        }
    }
}


int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    cin >> N >> M; 
    REP(i, N) REP(j, M){ cin >> grid[i][j]; if(grid[i][j] == 'R') start = mp(i, j);}
    queue<pi> q;
    bool flooded[N+1][M+1]; int initial_count = 1; memset(flooded, false, sizeof(flooded));
    q.push(start); flooded[start.fi][start.se] = true;
    while(!q.empty()) {
        auto it = q.front(); q.pop();
        for(auto& [x, y] : dir) {
            int nx = it.fi + x; int ny = it.se + y;
            if(nx >= 0 && nx < N && ny >= 0 && ny < M && !flooded[nx][ny] && grid[nx][ny] == '.') {
                flooded[nx][ny] = true; initial_count++;
                q.push(mp(nx, ny));
            }
        }
    }
    int cur = 0; memset(cmp, -1, sizeof(cmp)); memset(sizee, 0, sizeof(sizee));

    REP(i, N) {
        REP(j, M) {
            if(grid[i][j] == '.' && cmp[i][j] == -1) {
                bfs(i, j, cur);
                cur++;
            }
        }
    }

    int ans = initial_count;
    REP(i, N) {
        REP(j, M) {
            if(grid[i][j] != 'X') continue;
            unordered_set<int> us; int e = 0;
            bool adj = false;
            for(auto& [x, y] : dir) {
                int nx = i + x; int ny = j + y;
                if(nx < 0 || nx >= N || ny < 0 || ny >= M) continue;

                if(flooded[nx][ny]) { adj = true; continue;}

                int c_id = cmp[nx][ny]; if(c_id == -1) continue;
                
                if(us.count(c_id)) continue;
                us.insert(c_id);
                e += sizee[c_id];
            }
            if(adj) ans = max(ans, e + initial_count+1);
        }
    }
    cout << ans << "\n";
    return 0;
}   