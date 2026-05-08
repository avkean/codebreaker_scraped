// i hate bitwise operations

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

#define fi first
#define se second
typedef pair<int, int> pii;
#define eb emplace_back

const int MAXN = 200001, MAXM = 1<<7;
int n;
ll ans=0;
vector<pii> al[MAXN];
int dp[MAXN][MAXM], dp2[MAXN][MAXM], p[MAXN], q[MAXN], pc[MAXN];

signed main(){
    cin.tie(0); ios_base::sync_with_stdio(0);
    cin >> n;
    for(int i=0, a, b, c; i<n-1; i++){
        cin >> a >> b >> c;
        a--; b--; c--;
        al[a].eb(b, c);
        al[b].eb(a, c);
    }
    p[0] = -1;
    auto ql = q, qr = q;
    *(qr++) = 0;
    while(ql != qr){
        int x = *(ql++);
        for(auto nx: al[x]){
            auto [nn, nc] = nx;
            if(nn == p[x]) continue;
            p[nn] = x;
            pc[nn] = nc;
            *(qr++) = nn;
        }
    }
    for(auto pt = q+n-1; pt >= q; pt--){
        auto i = *pt;
        int pcmsk = 1<<pc[i];
        dp[i][0]++;
        dp2[i][0]++;
        for(int msk=0; msk<MAXM; msk++){
            int msk2 = (~(msk | pcmsk)) & (MAXM-1);
            ans += 1ll * dp[i][msk] * dp2[p[i]][msk2];
        }
        ans += dp[i][MAXM-1];
        if(!i) break;
        for(int msk=0; msk<MAXM; msk++){
            dp[p[i]][msk | pcmsk] += dp[i][msk];
            if(msk & (pcmsk)) continue;
            dp2[p[i]][msk | pcmsk] += dp2[i][msk];
            dp2[p[i]][msk] += dp2[i][msk];
        }
    }
    cout << ans*2;
    return 0;
}