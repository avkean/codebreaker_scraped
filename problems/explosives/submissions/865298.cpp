#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define pb push_back

#ifdef reimufumo
#define owo(x) cerr << x
#else
#define owo(x) (void(0))
#endif

ll read() {
    ll f = 1, s = 0;
    char c = getchar();
    while (c < '0' || c > '9') {
        if (c == '-') f = -1;
        c = getchar();
    }
    while (c >= '0' && c <= '9') {
        s = s * 10 + c - '0';
        c = getchar();
    }
    return f * s;
}

const ll MAX = 1020;

ll n, c;
ll a[MAX], b[MAX];

array<ll, 2> ab[MAX * 2ll];
ll cost = 0;
map<ll, vector<ll>> steps;

ll dfs(ll l, ll dep) {
    ll r = l + 1;
    steps[dep / c].pb(ab[l][0]);
    while (ab[r][1] == ab[l][1]) {
        r = dfs(r, dep + 1) + 1;
    }
    steps[dep / c].pb(ab[r][0]);
    if (dep % c == 0) cost += ab[r][0] - ab[l][0];
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    n = read(), c = read();
    for (int i = 1; i <= n; i++) a[i] = read();
    for (int i = 1; i <= n; i++) b[i] = read();
    
    for (int i = 1; i <= n; i++) ab[i] = {a[i], 1};
    for (int i = 1; i <= n; i++) ab[i + n] = {b[i], -1};
    sort(ab + 1, ab + n * 2ll + 1);

    ll l = 1;
    vector<ll> ans;
    while (l <= n * 2) {
        ll r = dfs(l, 0);
        for (auto [d, v] : steps) {
            if (ab[l][1] == -1) reverse(v.begin(), v.end());
            for (ll x : v) ans.pb(x);
        }
        steps.clear();
        l = r + 1;
    }
    cout << cost << '\n';
    for (ll x : ans) cout << x << ' ';

    #ifdef reimufumo
    for (int i = 1; i <= n * 2ll; i++) cerr << ab[i][0] << ' ' << ab[i][1] << '\n';
    #endif
}