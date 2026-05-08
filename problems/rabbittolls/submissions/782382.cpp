#include <bits/stdc++.h>
using namespace std;
#define int long long
#define maxn 100007
#define inf LLONG_MAX / 20
#define REP(i, n) for(int i = 0;i < n;i++)
#define pi pair<int, int>
#define vi vector<int>
#define fi first
#define se second
#define ti tuple<int, int, int>
#define mp make_pair
#define input1() int t; cin >> t; while(t--) solve()
#define input2() solve()
const int mod = 1e9 + 7;

void solve() {
    int N, M;cin>>N>>M; vector<vector<pair<pi, int>>> adj(N+1);
    REP(i, M) {
        int a,b,c,d; cin>>a>>b>>c>>d; a--; b--;
        adj[a].push_back({mp(b,c), d});
        adj[b].push_back({mp(a,c), d});
    }
    priority_queue<pi, vector<pi>, greater<>>pq;
    pq.push(mp(0, 0));
    vi visited(N+1, inf); visited[0] = 0;
    while(!pq.empty()) {
        auto it = pq.top(); pq.pop();
        if(it.fi > visited[it.se]) continue;
        for(auto i : adj[it.se]) {
            int newnode = i.fi.fi; int newcost = i.fi.se + visited[it.se];
            if(newcost < visited[newnode]) {
                visited[newnode] = newcost; pq.push({newcost, newnode});
            }
        }
    } //visited[x] stores the min possible to reach x, we now need to find the min length
    while(!pq.empty()) pq.pop(); //use same pq
    pq.push(mp(0, 0)); vi minlength(N+1, inf); minlength[0] = 0;
    while(!pq.empty()) {
        auto it = pq.top(); pq.pop();
        if(it.fi > minlength[it.se]) continue;
        for(auto i : adj[it.se]) {
            if(visited[it.se] + i.fi.se == visited[i.fi.fi]) {
                int newnode = i.fi.fi; int newlength = i.se + minlength[it.se];
                if(newlength < minlength[newnode]) {minlength[newnode]=newlength; pq.push(mp(newlength, newnode));}
            }
        }
    }
    cout << visited[N-1] << " " << minlength[N-1] << "\n";
}

int32_t main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    solve();
    return 0;
}