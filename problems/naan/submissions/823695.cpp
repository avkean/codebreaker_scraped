#include <bits/stdc++.h>
using namespace std;
#define int long long
#define REP(i, n) for (int i = 0; i < n; i++)
#define REP0(i, x, n) for (int i = x; i < n; i++)
#define pi pair<int, int>
#define mp make_pair
#define fi first
#define se second
#define ipii pair<double, pair<pi, pi>> 
int L, N, arr[2010][2010], pref[2010][2010];
bool taken[2010];
int ans[2010];

int gcd(int a, int b) {
    while (b) {
        a %= b;
        swap(a, b);
    }
    return a;
}

void solve() {
    vector<priority_queue<ipii, vector<ipii>, greater<ipii>>> heap(2010);
    memset(taken, 0, sizeof(taken));
    memset(ans, 0, sizeof(ans));

    if (!(cin >> N >> L)) return;

    REP(i, N) {
        REP(j, L) {
            cin >> arr[i][j];
            arr[i][j] *= N;
            if (j == 0) pref[i][j] = arr[i][j];
            else pref[i][j] = pref[i][j - 1] + arr[i][j];
        }
    }

    REP(i, N) {
        int unit = pref[i][L - 1] / N; 
        for (int j = 1; j < N; j++) {
            int tar = unit * j;
            int ind = lower_bound(pref[i], pref[i] + L, tar) - pref[i]; 
            int prevh = (ind == 0) ? 0 : pref[i][ind - 1];
            int den = arr[i][ind];
            int num = ind * den + (tar - prevh);
            double val = (double)num / den;
            heap[j].push(mp(val, mp(mp(num, den), mp(i, j))));
        }
    }

    REP0(i, 1, N) {
        while (!heap[i].empty()) {
            auto cur = heap[i].top(); 
            heap[i].pop();
            int person_id = cur.se.se.fi;
            if (taken[person_id]) continue;

            int g = gcd(cur.se.fi.fi, cur.se.fi.se);
            cout << cur.se.fi.fi / g << " " << cur.se.fi.se / g << "\n";
            ans[i - 1] = person_id + 1;
            taken[person_id] = true;
            break;
        }
    }

    REP(i, N) if (!taken[i]) ans[N - 1] = i + 1;
    REP(i, N) cout << ans[i] << (i == N - 1 ? "" : " ");
    cout << "\n";
}

int32_t main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    solve();
    return 0;
}