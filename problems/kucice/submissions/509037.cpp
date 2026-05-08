#include <bits/stdc++.h>
using namespace std;
#define int long long
#define double long double
#define MOD 1000000007
#define INF 1000000000000000000

const double PI = 2*acos(0.0);

struct pt {
    double x, y;
    pt(double _x, double _y) {
        x = _x; y = _y;
    }
};

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int n, x, y, ans = 0;
    cin >> n;
    int p2[n+1];
    p2[0] = 1;
    for(int i = 1; i <= n; i++) p2[i] = p2[i-1] * 2 % MOD;
    vector<pt> a;
    for(int i = 0; i < n; i++) {
        cin >> x >> y;
        a.push_back(pt(x,y));
    }
    for(int i = 0; i < n; i++) {
        vector<double> v;
        ans = (ans + p2[n]-1) % MOD;
        for(int j = 0; j < n; j++) if(i != j) {
            v.push_back(atan2(a[j].y-a[i].y, a[j].x-a[i].x));
        }
        sort(v.begin(), v.end());
        for(int j = 0; j < n-1; j++) v.push_back(v[j]+2*PI);
        int idx = 0;
        for(int j = 0; j < n-1; j++) {
            while(v[idx] < v[j] + PI) idx++;
            ans = (ans - p2[idx-j-1] + MOD) % MOD;
        }
    }
    cout << ans << '\n';
}
