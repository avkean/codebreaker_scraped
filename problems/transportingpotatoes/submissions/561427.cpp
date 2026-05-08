#include <bits/stdc++.h>
using namespace std;
#define pb push_back
#define mp make_pair
#define pii pair<ll, ll>
#define fi first
#define se second
#define elif else if
typedef long long ll;

const char cha = '\\';

int main() {
    ios_base::sync_with_stdio(0); cin.tie(0);
    ll n, m, k, stax, stay;
    cin >> n >> m >> k;
    ll cost[n][m];
    ll ans[n+1][m+1];
    ll x, xx, yy;
    char h;
    char c[n][m];
    priority_queue<pair<ll, pair<ll, ll>>, vector<pair<ll, pair<ll, ll>>>, greater<>> hah;
    for (ll i = 0; i < n; i++) {
        for (ll j = 0; j < m; j++) {
            cin >> x;
            cost[i][j] = x;
        }
    }
    for (ll i = 0; i < n; i++) {
        for (ll j = 0; j < m; j++) {
            cin >> h;
            c[i][j] = h;
        }
    }
    for (ll i = 0; i <= n; i++) {
        for (ll j = 0; j <= m; j++) {
            ans[i][j] = LLONG_MAX;
        }
    }
    cin >> stax >> stay;
    stax--; stay--;
    ans[stax][stay] = 0;
    hah.push(mp(0, mp(stax, stay)));
    while (!hah.empty()) {
        xx = hah.top().se.fi;
        yy = hah.top().se.se;
        hah.pop();
            // cout << xx << ' ' << yy << " !!!\n";
            if (xx>0 && yy>0) {
                    if (ans[xx-1][yy-1] > ans[xx][yy]+(c[xx-1][yy-1] != cha)*cost[xx-1][yy-1]) {
                        ans[xx-1][yy-1] = ans[xx][yy]+(c[xx-1][yy-1] != cha)*cost[xx-1][yy-1];
                        hah.push(mp(ans[xx-1][yy-1], mp(xx-1, yy-1)));
                    }
            }
            if (xx<n && yy>0) {
                    if (ans[xx+1][yy-1] > ans[xx][yy]+(c[xx][yy-1] != '/')*cost[xx][yy-1]) {
                        ans[xx+1][yy-1] = ans[xx][yy]+(c[xx][yy-1] != '/')*cost[xx][yy-1];
                        hah.push(mp(ans[xx+1][yy-1], mp(xx+1, yy-1)));
                    }
            }
            if (xx>0 && yy<m) {
                    if (ans[xx-1][yy+1] > ans[xx][yy]+(c[xx-1][yy] != '/')*cost[xx-1][yy]) {
                        ans[xx-1][yy+1] = ans[xx][yy]+(c[xx-1][yy] != '/')*cost[xx-1][yy];
                        hah.push(mp(ans[xx-1][yy+1], mp(xx-1, yy+1)));
                    }
            }
            if (xx<n && yy<m) {
                    if (ans[xx+1][yy+1] > ans[xx][yy]+(c[xx][yy] != cha)*cost[xx][yy]) {
                        ans[xx+1][yy+1] = ans[xx][yy]+(c[xx][yy] != cha)*cost[xx][yy];
                        hah.push(mp(ans[xx+1][yy+1], mp(xx+1, yy+1)));
                    }
            }
    }
    for (ll i = 0; i <= n; i++) {
        for (ll j = 0; j <= m; j++) {
            if (ans[i][j] == LLONG_MAX) cout << -1;
            else cout << ans[i][j];
            if (j == m) cout << "\n";
            else cout << ' ';
        }
    }
}

/*
- Use getline(cin, [string var]); to grab the ENTIRE string because it is safer
- "typedef" to shorten data types, ex long long -> ll
- #define to change commands
- __LINE__ shows the line of code it's currently running
- #v shows the name of the variable itself
- vector<data_type> variable_name(n, x) creates a vector of size n, all containing value x
- stable_partition(l, r, f) means that from iterator l to r, a function f will be executed. {a<ll>, b<ll>}. If f's value if true, the value of iterator relocated to a. else go to b. replaces the value of iterator from l to r.
- LLONG_MAX is max of long long
- using [var] = [type] allows for shortening/customisation of code
*/