#include <bits/stdc++.h>
using namespace std;
#define int long long
#define REP(i, n) for (int i = 0; i < n; i++)
#define REP0(i, x, n) for (int i = x; i < n; i++)
#define pi pair<int, int>
#define mp make_pair
#define vi vector<int>
#define fi first
#define se second
#define pii pair<int, pi>
#define ipii pair<int,pair<pi,int>>
#define t 

int H,W,Q,sz[1010][1010];
pii arr[1'000'020];
pi parent[1010][1010];
ipii query[10'000'000];
bool matrix[1010][1010];
int ans[10'000'000];
pi dir[4] = {{0,1}, {0,-1}, {1,0}, {-1,0}};

pi fparent(int a, int b) {
    if(parent[a][b].fi == a && parent[a][b].se == b) return mp(a,b);
    return parent[a][b] = fparent(parent[a][b].fi, parent[a][b].se);
}

void merge(pi a, pi b) {
    pi parenta = fparent(a.fi, a.se); pi parentb = fparent(b.fi, b.se);
    if(parenta == parentb) return; //size of parent a should be bigger than b
    if(sz[parenta.fi][parenta.se] < sz[parentb.fi][parentb.se]) swap(parenta,parentb);
    parent[parentb.fi][parentb.se] = parenta;
    sz[parenta.fi][parenta.se] += sz[parentb.fi][parentb.se];
}


void solve() {
    cin>>H>>W>>Q;
    int cnt = 0;
    REP(i, H) {
        REP(j,W) {
            cin >> arr[cnt].fi; arr[cnt].se = mp(i,j);
            parent[i][j] = mp(i,j); sz[i][j] = 1; cnt++;
        }
    }
    REP(i,Q) {
        int a,b;cin>>a>>b;a--;b--;
        query[i].se.fi.fi = a; query[i].se.fi.se = b;cin>> query[i].fi; query[i].se.se = i;
    }
    sort(query, query + Q, [](const ipii& a, const ipii& b) { return a.fi < b.fi;});
    sort(arr, arr + (H*W), [](const pii& a, const pii& b) { return a.fi < b.fi;});
    
    int ind = 0;
    REP(q, Q) {
        while(ind < (H*W) && arr[ind].fi < query[q].fi) {
            int x = arr[ind].se.fi; int y = arr[ind].se.se;
            if(matrix[x][y]) continue;
            matrix[x][y] = true;
            for(auto i : dir) {
                int nx = x + i.fi; int ny = y + i.se;
                if(nx < 0 || nx >= H || ny < 0 || ny >= W) continue;
                if(matrix[nx][ny]) {
                    merge(mp(x,y), mp(nx,ny));
                }
            }
            ind++;
        }
        int q1 = query[q].se.fi.fi, q2 = query[q].se.fi.se, qind = query[q].se.se;
        if(matrix[q1][q2]) {
            pi ans0 = fparent(q1,q2);
            ans[qind] = sz[ans0.fi][ans0.se];
        }
        else ans[qind] = 0;
    }
    REP(i,Q) cout << ans[i] << "\n";
    return;
}

int32_t main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    solve();
    return 0;
}