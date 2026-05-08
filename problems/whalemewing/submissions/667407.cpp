#include <bits/stdc++.h>
#define ll long long
#define ff first
#define ss second
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n;
    cin >> n;

    map<string, ll> sharpness;
    vector<pair<string, ll>> events(n);

    for (int i = 0; i < n; ++i) {
        string name;
        ll sm;
        cin >> name >> sm;
        sharpness[name] += sm;
        events[i] = {name, sm};
    }

    ll max_sharpness = LLONG_MIN;
    for (auto &[name, s] : sharpness) {
        max_sharpness = max(max_sharpness, s);
    }

    sharpness.clear();
    for (int i = 0; i < n; ++i) {
        auto &[name, sm] = events[i];
        sharpness[name] += sm;
        if (sharpness[name] >= max_sharpness) {
            ll final = 0;
            for (auto &[n2, s] : events) {
                if (n2 == name) final += s;
            }
            if (final == max_sharpness) {
                cout << name << '\n';
                return 0;
            }
        }
    }

    return 0;
}
