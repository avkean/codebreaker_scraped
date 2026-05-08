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



int32_t main() {
    int n, m; cin >> n >> m;
    vvi v(n, vi(n, 0));
    for (int i = 0; i < m; i++) {int a, b; cin >> a >> b; v[a][b] = 1;}
    vvi dp(n, vi(n, 0));
    for (int i = 0; i < n; i++) if (v[0][i] == 0) dp[0][i] = 1;
    for (int i = 0; i < n; i++) if (v[i][0] == 0) dp[i][0] = 1;
    if (m < n*n) {
        int ans = 1;
        for (int i = 1; i < n; i++) {
            for (int j = 1; j < n; j++) {
                if (v[i][j] == 1) continue;
                dp[i][j] = min(dp[i-1][j-1], min(dp[i-1][j], dp[i][j-1]))+1;
                ans = max(dp[i][j], ans);
            }
        }
        cout << ans;
    } else {
        cout << 0;
    }
    return 0;
}