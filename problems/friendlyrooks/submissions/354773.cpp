#include <bits/stdc++.h>
using namespace std;

#define int long long

int a[100], b[100], c[100], l[200001], r[200001];

bool cmp(pair<int, pair<int, int>> &d, pair<int, pair<int, int>> &e) {
    if (d.second.second == e.second.second) {
        return d.second.first < e.second.first;
    }
    return d.second.second < e.second.second;
}

int32_t main() {
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 0; i < k; i++) {
        cin >> a[i] >> b[i] >> c[i];
    }
    for (int i = 1; i <= n; i++) {
        l[i] = 1;
        r[i] = m;
        for (int j = 0; j < k; j++) {
            int ai = a[j] * i;
            int needed = c[j] - ai;
            if (ai == c[j]) {
                if (b[j] > 0) {
                    r[i] = 0;
                }
            } else if (ai < c[j]) {
                if (b[j] <= 0) {
                    continue;
                }
                r[i] = min(r[i], needed / b[j]);
            } else {
                if (b[j] >= 0) {
                    r[i] = 0;
                } else {
                    if (needed % b[j] == 0) {
                        l[i] = max(l[i], needed / b[j]);
                    } else {
                        l[i] = max(l[i], needed / b[j] + 1);
                    }
                }
            }
        }
    }
    vector<pair<int, pair<int, int>>> v;
    set<int> s;
    for (int i = 1; i <= m; i++) {
        s.insert(i);
    }
    for (int i = 1; i <= n; i++) {
        if (l[i] > r[i]) {
            continue;
        }
        v.push_back({i, {l[i], r[i]}});
    }
    sort(v.begin(), v.end(), cmp);
    int count = 0;
    vector<pair<int, int>> t;
    for (int i = 0; i < v.size(); i++) {
        auto j = s.lower_bound(v[i].second.first);
        if (j != s.end() && *j <= v[i].second.second) {
            count++;
            t.push_back({v[i].first, *j});
            s.erase(j);
        }
    }
    cout << count << '\n';
    for (auto i: t) {
        cout << i.first << " " << i.second << '\n';
    }
}