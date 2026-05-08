#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int c, p;
    cin >> c >> p;

    vector<pair<int,int>> contests(c), problems(p);
    for (auto& [m, s] : contests) cin >> m >> s;
    for (auto& [q, d] : problems) cin >> q >> d;

    // Sort contests by minimum quality ascending
    sort(contests.begin(), contests.end());

    // For each problem, find max s[i] where m[i] <= q[j]
    // Process problems in order of increasing quality
    vector<int> idx(p);
    iota(idx.begin(), idx.end(), 0);
    sort(idx.begin(), idx.end(), [&](int a, int b){
        return problems[a].first < problems[b].first;
    });

    ll ans = 0;
    int ci = 0;
    int bestS = 0; // running max s among eligible contests

    for (int pi : idx) {
        auto [q, d] = problems[pi];
        // Unlock all contests with m[i] <= q
        while (ci < c && contests[ci].first <= q) {
            bestS = max(bestS, contests[ci].second);
            ci++;
        }
        // Submit only if net gain is positive
        if (bestS > d) {
            ans += bestS - d;
        }
    }

    cout << ans << "\n";
    return 0;
}