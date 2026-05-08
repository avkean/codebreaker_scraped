#include<bits/stdc++.h>
using namespace std;

#define int long long
#define endl "\n"
#define INF 1000001
void fastio() {
	ios::sync_with_stdio(false);
    cin.tie(nullptr); cout.tie(nullptr);
}

typedef vector<int> vi;
typedef vector<pair<int, int>> vii;
typedef vector<tuple<int, int, int>> vt3;
typedef vector<vector<tuple<int, int, int>>> cancervt3;
typedef vector<vector<int>> vvi;
typedef vector<vector<pair<int, int>>> vvii;
typedef vector<vector<pair<int, double>>> vvid;
typedef vector<bool> vb;
typedef set<int> si;
typedef map<int, int> mii;
typedef unordered_map<int, int> umii;
typedef priority_queue<int> pi;
typedef deque<int> di;
typedef set<pair<int, int>> sii;
typedef pair<int, int> pii;
typedef priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pqDij;
typedef priority_queue<int, vector<int>, greater<int>> pqMin;

int target;
int d = 0;
void dfs(int n, int p, vvi& adj, int dist) {
    if (dist > d) {target = n; d = dist;}
    for (int i: adj[n]) if (i != p) dfs(i, n, adj, dist+1);
}

int32_t main() {
    int nA; cin >> nA;
    vvi A(nA+1);
    for (int i = 0; i < nA-1; i++) {int a, b; cin >> a >> b; A[a].push_back(b); A[b].push_back(a);}
    int nB; cin >> nB;
    vvi B(nB+1);
    for (int i = 0; i < nB-1; i++) {int a, b; cin >> a >> b; B[a].push_back(b); B[b].push_back(a);}
    dfs(1, 0, A, 0);
    dfs(target, 0, A, 0);
    int dA = d;
    target = 0;
    d = 0;
    dfs(1, 0, B, 0);
    dfs(target, 0, B, 0);
    int dB = d;
    int ans = max((dA+1)/2 + 1 + (dB+1)/2, max(dA, dB));
    cout << ans;
    
    
    return 0;
}