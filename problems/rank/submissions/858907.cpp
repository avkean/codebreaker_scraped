#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pll = pair<ll,ll>;
using vll = vector<ll>;
#define fi first
#define se second
#define REP(i,a,n) for (long long i = (a); i <= (n); i++)
#define REVREP(i,n,a) for (long long i = (n); i >= (a); i--)
#define MASK(i) (1LL << (i)) // returns 2^i
#define INF LLONG_MAX/4
#define LOG 22LL
vector<vector<ll>> adj;
vector<ll> top_sort;
vector<ll> state;

bool dfsgotcycle(ll node) {
    state[node] = 1; // visiting

    for (ll next : adj[node]) {
        if (state[next] == 1) {
            return true; // cycle found
        }
        if (state[next] == 0) {
            if (dfsgotcycle(next)) return true;
        }
    }

    state[node] = 2; // finished
    top_sort.push_back(node);
    return false;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    ll n, k; cin >> n >> k;
    adj.resize(n+1);
    state.resize(n+1);
    while (k--){

        ll x, y, z; char c1, c2;
        cin >> x >> c1 >> y >> c2 >> z;
        if (c1 == ',') {
            if (c2 == '>'){
                adj[x].push_back(z);
                adj[y].push_back(z);
            }
            else {
                adj[z].push_back(x);
                adj[z].push_back(y);
            }
        }

        else if (c2 == ',') {
            if (c1 == '>'){
                adj[x].push_back(y);
                adj[x].push_back(z);
            }
            else {
                adj[y].push_back(x);
                adj[z].push_back(x);
            }
        }
    }

    bool has_cycle = false;

    for (int i = 1; i <= n; i++) {
        if (state[i] == 0) {
            if (dfsgotcycle(i)) {
                has_cycle = true;
                break;
            }
        }
    }
	reverse(top_sort.begin(), top_sort.end());
    if (has_cycle == true) cout << "0";
    else for (auto i : top_sort) cout << i << " ";  
}