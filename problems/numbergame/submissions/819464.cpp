#include <bits/stdc++.h>
using namespace std;
#define int long long
#define maxn 100007
#define inf LLONG_MAX / 20
#define REP(i, n) for (int i = 0; i < n; i++)
#define REP0(i, x, n) for (int i = x; i < n; i++)
#define pi pair<int, int>
#define vi vector<int>
#define fi first
#define se second
#define ti tuple<int, int, int>
#define mp make_pair

int N,X,a[1010],b[1010],c[1010];
int ans = -inf;

void solve() {
    cin>>N>>X; REP(i,N) cin >> a[i]; REP(i,N) cin >> b[i]; REP(i,N) cin >> c[i];
    sort(c, c + N);
    REP(i,N) {
        REP(j,N) {
            int x = a[i] * b[j];
            int t = X - x;
            auto *k = lower_bound(c, c + N, t);
            if(k == c + N) {
                int u = x + c[N-1];
                if(abs(u - X) < abs(ans - X)) {
                    ans = u;
                }
                else if (abs(u - X) == abs(ans - X)) ans = max(u, ans);
            }
            else if(k == c) {
                int u = x + c[0];
                if(abs(u - X) < abs(ans - X)) ans = u;
                else if (abs(u - X) == abs(ans - X)) ans = max(u, ans);
            }
            else {
                int idx = k - c;
                int u = x + c[idx];
                int u1 = x + c[idx-1];
                int ans1 = 0;
                if(abs(u - X) < abs(u1 - X)) ans1 = u;
				else if(abs(u - X) > abs(u1 - X)) ans1 = u1;
				else ans1 = max(u, u1);  
                if(abs(ans1 - X) < abs(ans - X)) ans = ans1;
                else if (abs(ans1 - X) == abs(ans - X)) ans = max(ans1, ans);

            }
        }
    }
    cout << ans << "\n";
    return;
}

int32_t main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
    solve();
    return 0;
}

