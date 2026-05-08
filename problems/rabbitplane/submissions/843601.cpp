#include <bits/stdc++.h>
using namespace std;

#define MOD1 1000000007
#define MOD2 998244353
#define fir first
#define sec second

#define int long long
#define pushf push_front
#define pushb push_back
#define popf pop_front
#define popb pop_back
#define mp make_pair
#define all(a) a.begin(), a.end()
#define lbound(v, x) lower_bound(all(v), x) - v.begin()
#define ubound(v, x) upper_bound(all(v), x) - v.begin()
#define chmax(a, b) a = max(a, b)
#define chmin(a, b) a = min(a, b)

#define FOR1(a) for (int _ = 0; _ < (a); ++_)
#define FOR2(i, a) for (int i = 0; i < (a); ++i)
#define FOR3(i, a, b) for (int i = (a); i < (b); ++i)
#define RFOR1(a) for (int _ = (a)-1; _ >= 0; --_)
#define RFOR2(i, a) for (int i = (a)-1; i >= 0; --i)
#define RFOR3(i, a, b) for (int i = (b)-1; i >= (a); --i)
#define overload3(a, b, c, d, ...) d
// Always choose the fourth argument to call. Hence, which function to call is determined by the number of given arguments.
#define REP(...) overload3(__VA_ARGS__, FOR3, FOR2, FOR1)(__VA_ARGS__)
#define RREP(...) overload3(__VA_ARGS__, RFOR3, RFOR2, RFOR1)(__VA_ARGS__)

typedef pair<int, int> pii;
typedef vector<int> vi;
typedef vector<bool> vb;
typedef vector<char> vc;
typedef vector<string> vs;
typedef vector<pii> vpii;
typedef vector<vi> vvi;
typedef vector<vb> vvb;
typedef vector<vc> vvc;
typedef vector<vpii> vvpii;
typedef queue<int> qi;
typedef queue<pii> qpii;
typedef deque<int> dqi;
typedef deque<pii> dqpii;
typedef priority_queue<int> pqi;
typedef priority_queue<pii> pqpii;
typedef priority_queue<int, vi, greater<int> > r_pqi;
typedef priority_queue<pii, vpii, greater<pii> > r_pqpii;

int n, d;
vi s;

bool check(int m) {
    int lim = n, prev = -1;
    int cnt = 0;
    REP(i, n) {
        if(prev == -1 || i - m / s[i] > prev) {
            chmin(lim, min(n-1, i + m / s[i]));
        }
        if(i >= lim) {
            lim = n;
            cnt++;
            prev = i;
        }
        // cerr<<i<<' '<<cnt<<' '<<m/s[i]<<' '<<lim<<' '<<prev<<endl;
    }
    return cnt <= d;
}

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin>>n>>d;
    s.resize(n);
    REP(i, n) {
        cin>>s[i];
    }
    // cout<<check(6)<<endl;
    int lo = 0, hi = 1e16;
    while(lo < hi) {
        int mid = (lo + hi) / 2;
        if(check(mid)) {
            hi = mid;
        }
        else {
            lo = mid + 1;
        }
    }
    cout<<lo;
}


