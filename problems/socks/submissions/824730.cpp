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
typedef multiset<pair<int, int>> msii;
typedef pair<int, int> pii;
typedef priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pqDij;
typedef priority_queue<int, vector<int>, greater<int>> pqMin;



int32_t main() {
    int n, k; cin >> n >> k;
    int ans = 0;
    vi v;
    for (int i = 0; i < n; i++) {
        int a; cin >> a;
        if (a < k) ans += a;
        else v.push_back(a);
    }
    if (k == 0) cout << 0;
    else if (v.empty()) cout << -1;
    else {
        int sz = v.size();
        ans += sz*(k-1);
        cout << ans+1;
    }
    return 0;
}
