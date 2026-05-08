#include <bits/stdc++.h>

using namespace std;
#define int long long
#define INF (int)1e18
#define endl '\n'
const int mod = 1000 * 1000 * 1000 + 7;
const int N = 100005;
#define f first
#define s second
#define rep(i, a, b) for(int i = (a); i < (b); i++)
#define rrep(i, a, b) for(int i = (a); i > (b); i--)
#define vi vector<int>
#define pii pair<int, int>
#define all(x) (x).begin(), (x).end()

mt19937_64 RNG(chrono::steady_clock::now().time_since_epoch().count());

/*

*/


void Solve() {
    int n, m, q;
    cin >> n >> m >> q;

    vector<int> a(m + 2);

    int dist = 0;
    for (int i = 0; i < q; i++) {
        int x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;

        int temp = abs(x1 - x2) ;

        for(int j = max(y1,y2)+1 ; j <= m ; j++){
            temp -=4;
            if (temp<0) break;
            a[j] += temp;
        }
        temp = abs(x1 - x2);
        for(int j = min(y1,y2)-1 ; j >= 1 ; j--){
            temp -=4;
            if (temp<0) break;
            a[j] += temp;
        }

        for (int j = min(y1, y2); j <= max(y1, y2); j++) {
            a[j] += abs(x1 - x2);
        }

        dist += (2 * abs(x1 - x2)) + (2 * abs(y1 - y2));
    }


    int mx = 0;
    for (int i = 0; i <= m; ++i) {
        mx = max(mx, a[i]);
    }


    cout << dist - mx << endl;
}

int32_t main() {
    auto begin = std::chrono::high_resolution_clock::now();
    ios_base::sync_with_stdio(false);
    cin.tie(0);



    int t = 1;
    //cin >> t;
    for (int i = 1; i <= t; i++) {
        //cout << "Case #" << i << ": ";
        Solve();
    }
    auto end = std::chrono::high_resolution_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(end - begin);
    cerr << "Time measured: " << elapsed.count() * 1e-9 << " seconds.\n";
    return 0;
}