#include <bits/stdc++.h>

using namespace std;

#define int long long
#define a first
#define b second
#define pb push_back
#define endl '\n'

vector <int> ans;
vector <pair <int, int>> sup;
vector <vector <int>> dpl(10002, vector <int>(2003, -1));
vector <vector <int>> dpr(10002, vector <int>(2003, -1));
vector <vector <int>> que;
void divi(int n, int l, int r, vector <int> q) {
    if(l > r) return;
    if(l == r) {for(int v:q) {(sup[l].a <= que[v][2]) ? ans[v] = sup[l].b:ans[v] = 0; } return;}
    int m = (l+r)/2;
    vector <int> query_left; vector <int> query_right;
    for(int i = l; i <= r; i++) {
        for(int j = 0; j <= 2000; j++) {dpl[i][j] = 0; dpr[i][j] = 0;}
    }
    for(int i = m; i >= l; i--) {
        int c = sup[i].a; int s = sup[i].b;
        for(int j = 0; j <= 2000; j++) {
            dpl[i][j] = max(dpl[i][j], dpl[i+1][j]);
            if((c+j) > 2000) continue;
            dpl[i][c+j] = max(dpl[i][c+j], dpl[i+1][j]+s);
            if(j != 0) {dpl[i][j] = max(dpl[i][j], dpl[i][j-1]);}
        }
    }
    for(int i = m+1; i <= r; i++) {
        int c = sup[i].a; int s = sup[i].b;
        for(int j = 0; j <= 2000; j++) {
            dpr[i][j] = max(dpr[i][j], dpr[i-1][j]);
            if((c+j) > 2000) continue;
            dpr[i][c+j] = max(dpr[i][c+j], dpr[i-1][j]+s);
            if(j != 0) {dpr[i][j] = max(dpr[i][j], dpr[i][j-1]);}
        }
    }
    for(int v:q) {
        if(que[v][1] <= m) {query_left.pb(v); continue;}
        if(que[v][0] > m) {query_right.pb(v); continue;}
        int low = que[v][0]; int hi = que[v][1]; int mx = que[v][2];
        //array dp[low], array dp[hi]; -> merge
        for(int i = 0; i <= mx; i++) ans[v] = max(ans[v], dpl[low][i]+dpr[hi][mx-i]);
    }
    divi(n, l, m, query_left); divi(n, m+1, r, query_right);
    return;
}

signed main() {
    //your code goes here
    //dnc
    ios_base::sync_with_stdio(0); cin.tie(nullptr); cout.tie(nullptr);
    int n; cin >> n;
    for(int i = 0; i < n; i++) {
        int c, s; cin >> c >> s;
        sup.pb({c, s});
    }
    int q; cin >> q;
    vector <int> query;
    for(int i = 0; i < q; i++) {
        int a, b, x; cin >> a >> b >> x; a--; b--;
        ans.pb(0); que.pb({a, b, x}); query.pb(i);
    }
    divi(n, 0, n-1, query);
    for(int x:ans) cout << x << endl;
    return 0;
}