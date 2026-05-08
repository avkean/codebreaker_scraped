#include "bits/stdc++.h"
using namespace std;
// #pragma GCC optimize("O3,unroll-loops")
// #pragma GCC target("avx2,bmi,bmi2,popcnt,lzcnt")
 
using ll = long long;   
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using str = string;
using ld = long double;
using db = double;
//--------------------
#define           F   first
#define           S   second
#define          pb   push_back
#define       sz(x)   (int)((x).size())
#define      all(x)   (x).begin(), (x).end()
#define     rall(x)   (x).rbegin(), (x).rend()
#define    mem(f,x)   memset(f , x , sizeof(f))
#define __lcm(x, y)   (1LL * ((x) / __gcd((x), (y))) * (y))

template<class T> bool maximize(T &a,const T &b){ return (a < b ? a = b, 1 : 0); }
template<class T> bool minimize(T &a,const T &b){ return (a > b ? a = b, 1 : 0); }
//--------------------
#define PROBLEM "test"

const int MOD = 1e9 + 7; // 998244353;
const ll INF = 1e18;
const db PI = acos(-1);
const int dx[4]{0, 1, 0, -1}, dy[4]{1, 0, -1, 0}; // U R D L
const int ddx[4]{-1, 1, 1, -1}, ddy[4]{1, 1, -1, -1}; // UR DR DL UL
 
//-----------------[PROBLEM SOLUTION]-----------------//

//xdp[i][j] = max(xdp[i - 1][j] + |x[i - 1] - x[i]|, ydp[i - 1][x[i]] + |y[i] - j|)
//ydp[i][j] = max(ydp[i - 1][j] + |y[i] - y[i - 1]|, xdp[i - 1][y[i]] + |x[i] - j|)
//pt = {x, value}, pt[0] for xdp, pt[1] for ydp

const int maxn = 1e6 + 16;
ll n, p[maxn][2], offset[2];
set<pll> st[2];

ll getY(ll x, ll z) {
    ll mn = INF;

    auto ub = st[z].upper_bound({x, INF});

    if (ub != st[z].begin())
        mn = min(mn, prev(ub) -> S + abs(x - prev(ub) -> F));

    if (ub != st[z].end())
        mn = min(mn, ub -> S + abs(x - ub -> F));

    return mn + offset[z];
}

void solve() {
    cin >> n;

    offset[0] = offset[1] = 0;
    for (int i = 0; i < n; i++)
        cin >> p[i][0] >> p[i][1];

    for (int z = 0; z < 2; z++)
        st[z].insert({0, abs(p[0][z])});

    for (int i = 1; i < n; i++) {
        pll pt[2];
        for (int z = 0; z < 2; z++)
            pt[z] = {p[i - 1][!z], getY(p[i][z], !z)};

        for (int z = 0; z < 2; z++) {
            offset[z] += abs(p[i][z] - p[i - 1][z]);
            ll mn = getY(pt[z].F, z);

            if(pt[z].S < mn) {
                pt[z].S -= offset[z];
                auto lb = st[z].lower_bound(pt[z]);

                while(st[z].size() && lb != st[z].begin() 
                    && pt[z].S + abs(pt[z].F - prev(lb) -> F) <= prev(lb) -> S)
                    st[z].erase(prev(lb));

                while(st[z].size() && lb != st[z].end() 
                    && pt[z].S + abs(pt[z].F - lb -> F) <= lb -> S)
                    lb = st[z].erase(lb);

                st[z].insert(pt[z]);
            }
        }
    }

    ll res = INF;
    for (int z = 0; z < 2; z++)
        for (auto pr : st[z])
            res = min(res, pr.S + offset[z]);

    cout << res << '\n';
}

int main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);

    if (fopen(PROBLEM".inp", "r")){
        freopen(PROBLEM".inp", "r", stdin);
        freopen(PROBLEM".out", "w", stdout);
    }

    constexpr bool MULTI_TEST = 0;
    int t = 1;
    if(MULTI_TEST) cin >> t;
    while(t--)
        solve();
}   