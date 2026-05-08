#include <bits/stdc++.h>
using namespace std;
#define ll long long

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n, c;
    cin >> n >> c;
    vector<pair<ll,ll>> pts(2 * n + 2, {0, 0});

    for (ll i = 1; i <= n; i++) {
        cin >> pts[i].first;
        pts[i].second = +1;
    }
    for (ll i = n + 1; i <= 2 * n; i++) {
        cin >> pts[i].first;
        pts[i].second = -1;
    }

    sort(pts.begin(), pts.begin() + (2 * n + 1));

    for (ll i = 1; i <= 2 * n; i++) {
        pts[i].second += pts[i - 1].second;
    }

    vector<ll> ans;
    ll cost = 0;
    ll on_truck = 0;

    while (true) {
        bool updated = false;
        on_truck = 0;
        for (ll i = 0; i <= 2 * n; i++) {
            ll target = min(c, max(0LL, pts[i].second));
            if (target != on_truck) {
                ans.push_back(i);
            }
            on_truck = target;
            pts[i].second -= on_truck;
            if (on_truck) {
                updated = true;
                cost += abs(pts[i + 1].first - pts[i].first);
            }
        }

        if (!updated) break;
    }

    while (true) {
        bool updated = false;
        on_truck = 0;
        for (ll i = 2 * n; i >= 0; i--) {
            ll target = min(c, max(0LL, -pts[i].second));
            if (target != on_truck) {
                ans.push_back(i + 1);
            }
            on_truck = target;
            pts[i].second += on_truck;
            if (on_truck) {
                updated = true;
                cost += abs(pts[i + 1].first - pts[i].first);
            }
        }

        if (!updated) break;
    }

    cout << cost << "\n";
    for (ll idx : ans) {
        cout << pts[idx].first << ' ';
    }
    cout << "\n";
}