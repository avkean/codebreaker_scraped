#include <bits/stdc++.h>
using namespace std;
#define int long long
#define all(x) (x).begin(), (x).end()
typedef pair<int, int> ii;

const int N=1000000;
int ct=0;
bool V[N]={false};
vector<int> adj[N];

void dfs(int s) {
    if(V[s]) return;
    V[s]=true;
    ct++; //nodes leading to that cycle
    for (auto i:adj[s]) dfs(i);
}

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    int n; cin >> n;
    int a[n];
    for (int i=0; i<n; i++) cin >> a[i];
    bool v[n]={false}; //tracking in general if node is visited
    vector<int> c; //c for cycle
    for (int i=0; i<n; i++) {
        if (v[i]) continue;
        int x=i;
        unordered_set<int> b;
        while (1) {
            auto p = b.find(x);
            if (p!=b.end()) {
                c.push_back(x);
                break;
            } //new cycle detected
            if (v[x]) break; //path into a detected cycle
            v[x]=true;
            b.insert(x);
            x=a[x]-1;
        }
    }
    for (int i=0; i<n; i++) adj[a[i]-1].push_back(i); //stores nodes leading to node a[i]
    int m=0, f; //m for max, f for first
    for (int j:c) {
        dfs(j);
        if (ct>m) { //updating most possible
            m=ct;
            f=j;
        }
        ct=0;
    }
    vector<int> ans;
    int x=f;
    while (1) { //getting all nodes in that cycle
        x=a[x]-1;
        ans.push_back(x+1);
        if (x==f) break;
    }
    cout << ans.size() << "\n"; //length of cycle
    for(int i:ans) cout << i << "\n";
    return 0;
}
