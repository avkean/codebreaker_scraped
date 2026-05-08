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

vvll dp;
vvll cur;
vvpii edges;
vll ans;

void dfs(int x, int p) {
    dp[x][0] = 1;
    cur[x][0] = 1;
    int l = edges[x].size(), ne, v;
    REP(i, l) {
        ne = edges[x][i].fir, v = (1 << (edges[x][i].sec));
        if(ne == p) {
            continue;
        }
        REP(j, 128) {
            cur[ne][j | v] += cur[x][j];
        }
        /*
        cerr<<x<<' '<<ne<<endl;
        REP(j, 128) {
            cerr<<cur[ne][j]<<' ';
            if((j+1) % 10 == 0) {
                cerr<<'e';
            }
        }
        cerr<<endl;*/
        dfs(ne, x);
        REP(j, 128) {
            dp[x][j | v] += dp[ne][j];
        }
        REP(j, 128) {
            cur[x][j | v] += dp[ne][j];
        }
    }
    FOR(i, 1, 128) {
        int t = __builtin_popcount(i);
        ans[t-1] += cur[x][i] - dp[x][i];
    }
}


int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int n, x, y, w;
    cin>>n;
    edges.resize(n);
    REP(i, n-1) {
        cin>>x>>y>>w;
        edges[x-1].pushb(mp(y-1, w-1));
        edges[y-1].pushb(mp(x-1, w-1));
    }
    dp = cur = vvll(n, vll(130, 0));
    ans = vll(8, 0);
    dfs(0, -1);
    REP(i, 7) {
        cout<<ans[i] * 2<<' ';
    }
}