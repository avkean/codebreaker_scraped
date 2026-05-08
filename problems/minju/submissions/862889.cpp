#include <bits/stdc++.h>
using namespace std;

template<typename T>
ostream& operator<<(ostream& os, const vector<T>& v) {
    os << "[";
    for (int i = 0; i < v.size(); ++i) os << v[i] << (i == v.size() - 1 ? "" : ", ");
    return os << "]";
}
void dbg_out() { cerr << endl; }
template<typename Head, typename... Tail>
void dbg_out(Head H, Tail... T) { cerr << ' ' << H; dbg_out(T...); }
#define dbg(...) cerr << "(" << #__VA_ARGS__ << "):", dbg_out(__VA_ARGS__)

typedef long long int ll;
typedef pair<int,int> pii;
typedef pair<ll,ll> pll;
typedef long double ld;
//#define mp make_pair
#define pb push_back
#define eb emplace_back
#define ti tuple<ll,ll,ll>
#define ff first 
#define ss second
#define rep(i,a,b) for(ll i=(a); i<(b); i++)
#define all(x) x.begin(),x.end()
#define sz(a) ((int) (a).size())
#define nl '\n'
#define cma <<','<<
ll mod = 1e9 + 7;
ll inf = 1e18;
const int maxn = 1e5+5;
const ll lg = 20;
mt19937_64 rng(chrono::system_clock::now().time_since_epoch().count());
//uniform_int_distribution<> dist(1, 2);
// inline ld gen_random(ld l, ld r) {
//     return uniform_real_distribution<ld>(l, r)(rng);
// }

int main(){ 
    ios::sync_with_stdio(0);
    cin.tie(0);

    int n, a, b;
    cin >> n >> a >> b;
    a--; b--;
    vector<vector<int>> adj(n);
    vector<int> deg(n);
    rep(i, 0, n) {
        int u, v;
        cin >> u >> v;
        u--; v--;

        adj[u].pb(v);
        adj[v].pb(u);
        deg[u]++;
        deg[v]++;
    }

    vector<int> vis(n), cyc(n, 1);
    queue<int> q;
    rep(i, 0, n) {
        if (deg[i] == 1) q.push(i);
    }
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        vis[u] = 1;
        cyc[u] = 0;

        for (auto v: adj[u]) {
            if (vis[v]) continue;
            deg[v]--;
            if(deg[v] == 1) q.push(v);
        }
    }

    fill(all(vis), 0);
    vector<int> d(n, -1);

    d[b] = 0;
    int closest;
    int len;

    while(!q.empty()) q.pop();
    q.push(b);
    while(!q.empty()) {
        int u = q.front();
        q.pop();
        if (cyc[u]) {
            closest = u;
            len = d[u];
            break;
        }

        for (auto v: adj[u]) {
            if (d[v] != -1) continue;
            d[v] = d[u] + 1;
            q.push(v);
        }
    }

    fill(all(d), -1);
    d[a] = 0;

    while(!q.empty()) q.pop();
    q.push(a);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        if (u == closest) {
            if (d[u] <= len) {
                cout << "NO";
                return 0;
            } else {
                cout << "YES";
                return 0;
            }
        }

        for (auto v: adj[u]) {
            if (d[v] != -1) continue;
            d[v] = d[u] + 1;
            q.push(v);
        }
    }


}
/*


*/