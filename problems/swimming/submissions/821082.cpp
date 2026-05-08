//naive dp without segment tree speedup
#include <bits/stdc++.h>
using namespace std;
#define int long long
#define maxn 100007
#define inf LLONG_MAX / 20
#define REP(i, n) for (int i = 0; i < n; i++)
#define REP0(i, x, n) for (int i = x; i < n; i++)
#define pi pair<int, int>
#define vi vector<int>
#define fi first
#define se second
#define ti tuple<int, int, int>
#define mp make_pair

int R,C, arr[1010][1010], sz[1010][1010];
pi height[1010][1010]; //store (x coordinates)
pi width[1010][1010]; //store (y coordinates)
pi parent[1010][1010];
bool processed[1010][1010];
bool checked[1010][1010];
pi dir[4] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
int ans = 0;

pi fparent(int a, int b) {
    if(parent[a][b].fi == a && parent[a][b].se == b) return mp(a,b);
    return parent[a][b] = fparent(parent[a][b].fi, parent[a][b].se);
}

pi merge_range(pi a, pi b) {
    //merge [a.fi, a.se] range with [b.fi, b.se] range
    return mp(min(a.fi, b.fi), max(a.se, b.se)); 
}

bool checker(int a, int b) {
    int minr = height[a][b].fi; int maxr = height[a][b].se;
    int minc = width[a][b].fi; int maxc = width[a][b].se;
    if(minr == 0 ||  maxr == R-1) return false;
    if(minc == 0 || maxc == C-1) return false;
    int h = maxr - minr + 1; int w = maxc - minc + 1;
    if(h * w != sz[a][b]   ) return false;
    return true;
}

void merge(pi a, pi b) {
    pi ra = fparent(a.fi, a.se); pi rb = fparent(b.fi, b.se);
    if(ra == rb) return;
    if(sz[ra.fi][ra.se] < sz[rb.fi][rb.se]) swap(ra, rb); // ra > rb
    height[ra.fi][ra.se] = merge_range(height[ra.fi][ra.se], height[rb.fi][rb.se]);
    width[ra.fi][ra.se] = merge_range(width[ra.fi][ra.se], width[rb.fi][rb.se]);
    parent[rb.fi][rb.se] = ra;  
    sz[ra.fi][ra.se] += sz[rb.fi][rb.se];
}

void solve() {
    ans = 0;
    memset(processed, 0, sizeof(processed));
    memset(checked, 0, sizeof(checked));
    cin >> R >> C;
    map<int, vector<pi>> Q; //value of height 
    REP(i, R) {
        REP(j, C) {
            cin >> arr[i][j];
            sz[i][j] = 0; //not yet built
            parent[i][j] = mp(i, j);
            Q[arr[i][j]].emplace_back(i,j);
            height[i][j] = mp(i,i);
            width[i][j] = mp(j,j);
        }
    }

    for(auto x : Q) {
        int height = x.fi; vector<pi> cells = x.se;
        vector<pi> to_be_processed;
        for(auto i : cells) {
            int X = i.fi; int Y = i.se;
            assert(processed[X][Y] == 0); 
            processed[X][Y] = true;
            sz[X][Y] = 1; //guaranteed to work
            for(auto q:dir) {
                int nx = X + q.fi; int ny = Y + q.se;
                if(nx < 0 || nx >= R || ny < 0 || ny >= C) continue;
                if(!processed[nx][ny]) continue; //mean that it is bigger
                merge(mp(X,Y), mp(nx, ny));
            }
            to_be_processed.push_back(mp(X,Y));
        }
         for(auto q:to_be_processed){
                pi rt = fparent(q.fi,q.se);
                if(checked[rt.fi][rt.se]) continue;
                checked[rt.fi][rt.se] = true;
                if(checker(rt.fi, rt.se)) {ans ++;}
        }
         for(auto q : to_be_processed) {
                pi rt = fparent(q.fi, q.se); 
                checked[rt.fi][rt.se] = false; 
         }
    }
    cout << ans << "\n";
    return;
}

int32_t main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    solve();
    return 0;
}

