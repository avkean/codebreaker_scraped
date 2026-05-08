//orz ryan shaw

#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxn = 5005;

ll N,K,arr[maxn][maxn];
ll up[maxn][maxn],diag[maxn][maxn];
int main() {
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N >> K;
    for(int i=1;i<=N;i++) for(int j=1;j<=N;j++) cin >> arr[i][j];

    for(int i=1;i<=N;i++) for(int j=1;j<=N;j++) up[i][j] = arr[i][j]+up[i-1][j];
    for(int i=1;i<=N;i++) for(int j=1;j<=N;j++) diag[i][j] = arr[i][j]+diag[i-1][j+1];
    ll ans = LLONG_MIN;
    for(int i=1;i<=N-K+1;i++){
        ll cur = 0;
        for(int j=1;j<=K;j++) cur += up[i+K-j][j]-up[i-1][j];
        ans = max(ans,cur);
        for(int j=K+1;j<=N;j++){
            cur += diag[i+K-1][j-K+1]-diag[i-1][j+1];
            cur -= up[i+K-1][j-K]-up[i-1][j-K];
            ans = max(ans,cur);
        }
    }
    cout << ans << '\n';
}