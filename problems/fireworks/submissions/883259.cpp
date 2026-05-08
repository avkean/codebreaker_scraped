#include <bits/stdc++.h>
using namespace std;

#define int long long
const int MAXN = 3e5+5;
priority_queue<int> pq[MAXN];
//set merging on slope tricks.
//you return the offset?

vector<pair<int,int>> adj[MAXN];
void dfs(int n, int p, int w) {
    int r = 0;
    for (auto i:adj[n]) {
        if (i.first != p) {
            dfs(i.first,n, i.second);
            if (pq[i.first].size() > pq[n].size()) {
                swap(pq[i.first], pq[n]);
            }
            //now we insert each of them
            while (pq[i.first].size()) {
                int x = pq[i.first].top(); pq[i.first].pop();
                pq[n].push(x);
            }
            r++;
        }
    }
    if (r==0) {
        pq[n].push(w); pq[n].push(w);
        return;
    }
    //then as you travel up a node
    while (r>1) {
        r--; pq[n].pop();
    }
    //shift the 1 changing point by w
    //shift the 0 changing point by w
    int zz = pq[n].top(); pq[n].pop();
    int zzz = pq[n].top(); pq[n].pop();
    pq[n].push(zz+w);
    pq[n].push(zzz+w); 
}

signed main() {
    int n,m; cin >> n >> m;
    int totalw = 0;
    for (int i = 2; i <= n+m; i++) {
        int p,c; cin >> p >> c;
        adj[i].push_back({p,c});
        adj[p].push_back({i,c});
        totalw += c;
    }
    dfs(1,0,0);
    vector<int> t; while (pq[1].size()) {
        int a = pq[1].top(); pq[1].pop(); t.push_back(a);
    }
    reverse(t.begin(), t.end());
    //your rightmost gradient WILL be 1.
    //so your leftmost gradient is 1-t.size()
    int slope = 1-t.size();
    int curpos = 0;
    //from smallest to largest
    int i = 0;
    while (slope < 0) {
        totalw += slope*(t[i]-curpos);
        curpos = t[i];
        slope++;
        i++;
    }
    cout << totalw;
}