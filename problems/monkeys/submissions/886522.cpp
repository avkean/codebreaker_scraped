#include <bits/stdc++.h>
using namespace std;

#define ll long long

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    ll n, k;
    cin >> n >> k;

    vector<pair<ll, char>> input(n);

    vector<ll> rt_odd;
    vector<ll> rt_even;
    vector<ll> lf_odd;
    vector<ll> lf_even;

    map<ll, ll> same_pos;

    for (int i = 0; i < n; i++) {
        cin >> input[i].first;
        same_pos[input[i].first]++;
    }

    string dir;
    cin >> dir;

    for (int i = 0; i < n; i++) {
        input[i].second = dir[i];
    }

    for (int i = 0; i < n; i++) {
        ll pos = input[i].first;
        char d = input[i].second;

        if (pos % 2 == 1) {
            if (d == 'L') {
                lf_odd.push_back(pos);
            } else {
                rt_odd.push_back(pos);
            }
        } else {
            if (d == 'L') {
                lf_even.push_back(pos);
            } else {
                rt_even.push_back(pos);
            }
        }
    }

    ll res = 0;

    for (auto [pos, cnt] : same_pos) {
        res += cnt * (cnt - 1) / 2;
    }

    sort(rt_odd.begin(), rt_odd.end());
    sort(lf_odd.begin(), lf_odd.end());

    sort(rt_even.begin(), rt_even.end());
    sort(lf_even.begin(), lf_even.end());

    ll lf_count = 0, rt_count = 0;

    for (ll y : lf_odd) {
        while (rt_count < (ll)rt_odd.size() && rt_odd[rt_count] < y) {
            rt_count++;
        }

        while (lf_count < (ll)rt_odd.size() && rt_odd[lf_count] < y - 2 * k) {
            lf_count++;
        }

        res += rt_count - lf_count;
    }

    lf_count = 0;
    rt_count = 0;

    for (ll y : lf_even) {
        while (rt_count < (ll)rt_even.size() && rt_even[rt_count] < y) {
            rt_count++;
        }

        while (lf_count < (ll)rt_even.size() && rt_even[lf_count] < y - 2 * k) {
            lf_count++;
        }

        res += rt_count - lf_count;
    }

    cout << res;
   return 0;
}