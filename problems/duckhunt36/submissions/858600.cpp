#include <iostream>
#include <vector>
#include <algorithm>
#include <queue>
#include <map>
#include <bitset>

using namespace std;

// Macros for convenience
#define ll long long
#define pb push_back
#define all(v) v.begin(), v.end()
#define sz(x) (ll)(x).size()
#define fast_io                  \
    ios::sync_with_stdio(false); \
    cin.tie(nullptr)

ll total_ans = 0;

struct Solver {
    ll n;
    ll total_size;
    const vector<ll>& sizes;
    ll& current_ma;

    template<int N>
    void solve() {
        bitset<N> dp;
        dp[0] = 1;
        for (ll s : sizes) {
            dp |= (dp << s);
        }

        ll ma = 0;
        for (int i = 0; i <= total_size; ++i) {
            if (dp[i]) {
                ma = max(ma, (ll)i * (total_size - i));
            }
        }
        current_ma = ma;
    }

    template<int N>
    void choose_size() {
        if (n <= N) {
            solve<N>();
        } else {
            if constexpr (N < 2000000) {
                choose_size<N * 2>();
            }
        }
    }
};

ll dfs(ll x, const vector<vector<ll>>& adj_list){
    ll total_size = 0;
    map<ll, ll> sizes_map;
    for (ll n: adj_list[x]){
        ll s = dfs(n, adj_list);
        total_size+=s;
        sizes_map[s]++;
        // cout << x << " " << n << endl;
    }
    vector<ll> sizes;
    for (auto [val, count]: sizes_map){
        if (count > 2){
            ll pairs = count / 2 - (1-count%2);
            sizes_map[val]-=2*pairs;
            sizes_map[2*val]+=pairs;
        }
        for (int j=0; j<sizes_map[val]; j++){
            sizes.push_back(val);
        }
    }

    ll ma = 0;

    if (total_size > 0 && sizes.size() > 1){
        // cout << total_size << endl;
        Solver s{(ll)total_size, total_size, sizes, ma};
        s.choose_size<1>();
    }
    total_ans += ma;
    return total_size+1;
}


void solve()
{
   ll n;
   cin >> n;
   vector<vector<ll>> adj_list(n);
   for (ll i=1; i<n; i++){
        ll x;
        cin >> x;
        adj_list[x-1].push_back(i);
   }
   dfs(0, adj_list);
   cout << total_ans << endl;
}

void setIO(string s)
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w", stdout);
}


int main()
{
    // setIO();
    fast_io;
    solve();
}