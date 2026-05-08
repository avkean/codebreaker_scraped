#include <bits/stdc++.h>
using namespace std;

int par[10010][1001];

int getp(int root, int p) {
    if (par[root][p] == p) return p;
    else return par[root][p]=getp(root, par[root][p]);
}

void join(int x, int y, int root) {
    x = getp(root, x);
    y = getp(root, y);
    par[root][x]=y;
}

int main() {
    int n, m, k; cin >> n >> m >> k;
    int ans[m];
    for (int r=0; r < k+5; r++) for (int i = 0; i < n; i++) par[r][i]=i;
    vector<pair<pair<int,int>, pair<int,int>>> edges(m);
    for (int i= 0; i < m; i++) cin >> edges[i].second.first >> edges[i].second.second >> edges[i].first.first, edges[i].first.second=i;
    for (int i =0; i < m; i++) {edges[i].second.first--; edges[i].second.second--;}
    sort(edges.begin(), edges.end());
    reverse(edges.begin(), edges.end());
    for (int i = 0; i < m; i++) {
        //Bullshit the answer
        int l=-1;
        int h=k+3;
        while (h-l > 1) {
            int mid=(h+l)/2;
            if (getp(mid, edges[i].second.second) == getp(mid, edges[i].second.first)) l=mid;
            else h=mid;
        }
        l++;
        if (l>=k) ans[edges[i].first.second]=0;
        else {
            join(edges[i].second.second, edges[i].second.first, l);
            ans[edges[i].first.second]=l+1;
        }
    }
    for (int i = 0; i < m; i++) cout << ans[i] << '\n';
}