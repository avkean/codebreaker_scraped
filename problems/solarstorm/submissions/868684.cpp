#include <bits/stdc++.h>
using namespace std;

#define MOD1 1000000007
#define MOD2 998244353
#define fir first
#define sec second
#define pushf push_front
#define pushb push_back
#define popf pop_front
#define popb pop_back
#define mp make_pair
#define all(a) a.begin(), a.end()
#define int long long
#define FOR(i, s, e) for(int i = s; i < e; i++)
#define RFOR(i, s, e) for(int i = e-1; i >= s; i--)
#define REP(i, n) FOR(i, 0, n)
#define RREP(i, n) RFOR(i, 0, n)

typedef long long ll;
typedef pair<int, int> pii;
typedef vector<int> vi;
typedef pair<ll, ll> pll;
typedef vector<ll> vll;
typedef vector<bool> vb;
typedef vector<char> vc;
typedef vector<string> vs;
typedef vector<pii> vpii;
typedef vector<pll> vpll;
typedef vector<vi> vvi;
typedef vector<vll> vvll;
typedef vector<vb> vvb;
typedef vector<vc> vvc;
typedef vector<vpii> vvpii;
typedef vector<vpll> vvpll;
typedef queue<int> qi;
typedef queue<ll> qll;
typedef queue<pii> qpii;
typedef queue<pll> qpll;
typedef deque<int> dqi;
typedef deque<ll> dqll;
typedef deque<pii> dqpii;
typedef deque<pll> dqpll;
typedef priority_queue<int> pqi;
typedef priority_queue<ll> pqll;
typedef priority_queue<pii> pqpii;
typedef priority_queue<pll> pqpll;
#define rev(x) x, vector<x>, greater<x>


signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, s, m;
    cin >> n >> s >> m;
    vll d(n+1);
    REP(i, n - 1) {
        cin >> d[i+1];
        d[i+1] += d[i];
    }
    d[n] = numeric_limits<ll>::max();
    vll pref(n+1);
    REP(i, n) {
        cin>>pref[i+1];
        pref[i+1] += pref[i];
    }
    vi r(n);
    vvi edge(n+1);
    int j = 0;
    REP(i, n) {
        while(d[j+1] - d[i] <= m) {
            j++;
        }
		//cerr<<i<<' '<<j<<endl;
        r[i] = j;
    }
    REP(i, n) {
        edge[r[r[i]]+1].pushb(i);
    }
    vi st;
    vll reach(n+1);
    function<void(int)> dfs = [&](int u) {
        if(st.size() < s) {
            reach[u] = n;
        }
        else {
            reach[u] = st[st.size() - s];
        }
        st.pushb(u);
        int x = edge[u].size();
        REP(i, x) {
            dfs(edge[u][i]);
        }
        st.popb();
    };
    for(int u : edge[n]) {
        dfs(u);
    }
    int p = 0;
    FOR(i, 1, n) {
        if(pref[reach[i]] - pref[i] > pref[reach[p]] - pref[p]) {
            p = i;
        }
    }
    int cnt = 0;
    for(int tmp = p; tmp != n && cnt != s; tmp = r[r[tmp]]+1, ++cnt);
    cout << cnt << '\n';
    p = r[p];
    cout << p+1;
    while(--cnt){
        p = r[r[p]+1];
        cout << ' ' << p+1;
    }
}