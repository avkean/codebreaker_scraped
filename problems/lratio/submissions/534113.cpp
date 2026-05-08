#include <iostream>
#include <algorithm>
#include <vector>
#include <cstring>
#include <map>
#include <unordered_map>
#include <set>
#include <queue>
#include <stack>
#include <cmath>
#include <climits>
#include <iomanip>
using namespace std;
#define double long double
#define MOD 1000000007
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
typedef priority_queue<int, vi, greater<int> > r_pqi;
typedef priority_queue<ll, vll, greater<ll> > r_pqll;
typedef priority_queue<pii, vpii, greater<pii> > r_pqpii;
typedef priority_queue<pll, vpll, greater<pll> > r_pqpll;

struct line{
    double m, c;
    line() {
        m = 1e18, c = 0;
    }
    line(double _m, double _c) {
        m = _m;
        c = _c;
    }
    double operator ()(ll x) {
        return (double)x / m + c;
    }
};

struct node {
    ll s, e, m;
    line val;
    node *l, *r;
    node(ll _s, ll _e) {
        s = _s;
        e = _e;
        m = (s+e)>>1;
        l = nullptr, r = nullptr;
    }
    void create() {
        l = new node(s, m);
        r = new node(m+1, e);
    }
    void update(line a) {
        if (a(s) > val(s)) {
            swap(a, val);
        }
        if (val(e) > a(e)) {
            return;
        }
        if (s == e) {
            return;
        }
        if (val.m < a.m) {
            swap(val, a);
        }
        if (l == nullptr) {
            create();
        }
        if (val(m) > a(m)) {
            r->update(a);
        } 
        else {
            swap(a, val);
            l->update(a);
        }
    }
    double query(ll p){
        if (s == e) {
            return val(p);
        }
        if (l == nullptr) {
            return val(p);
        }
        if (p <= m) {
            return max(val(p), l->query(p));
        }
        else {
            return max(val(p), r->query(p));
        }
    }
}*root;

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    root = new node(0, 1e9+5);
    ll n;
    cin>>n;
    vll dp(n);
    REP(i, n) {
        ll a;
        cin>>a;
        dp[i] = root->query(a);
        root->update(line(a, dp[i]));
        cout<<dp[i]<<' ';
    }
}
