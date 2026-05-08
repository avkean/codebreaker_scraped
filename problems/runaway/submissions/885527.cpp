#include <bits/stdc++.h>
using namespace std;
#define ll long

int main() {
    cin.tie(0); cout.tie(0); ios::sync_with_stdio(0);

    ll N, M, Q; cin >> N >> M >> Q;
    priority_queue<ll, vector<ll>, greater<ll>> pq;

    ll G[M];
    for (ll i = 0; i < M; i++) {
        ll b; cin >> b;
        G[i] = b;
    }
    sort(G, G + M);
    for (ll i = 0; i < Q; i++) {
        ll q; cin >> q;
        // ll x = pref[q];
        ll r = upper_bound(G, G + M, q) - G;
        bool noLeft = r == 0;
        bool noRight = r == M;
        // cout << G[r-1] << " !\n";
        ll l = noLeft ? -1 : r - 1;
        if (noRight) {
            // cout <<" left";
            cout << N - G[l] << '\n';
        } else if (noLeft) {
            // cout << "right";
            cout << G[r] - 1 << '\n';
        } else {
            // cout << G[r] << " " << G[l] << '\n';
            cout << (G[r] - G[l]) / 2 << '\n';
        }
    }

    return 0;
}
