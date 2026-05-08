#include <bits/stdc++.h>
using namespace std;
#define int long long
#define INF 1000000000000000000
#define MOD 998244353

int gcd(int a, int b) {
    if(a > b) swap(a, b);
    if(a == 0) return b;
    else return gcd(a, b%a);
}
int lcm(int a, int b) {
    return a*b/gcd(a, b);
}

vector<int> lm;
int mp[2521];
int dp[20][48][2520][2], boun[20][48][2520][2];

int solve(int n) {
    vector<int> v;
    v.push_back(0);
    while(n) {
        v.push_back(n%10);
        n /= 10;
    }
    n = v.size();
    int p10 = 1;
    memset(dp, 0, sizeof(dp));
    memset(boun, 0, sizeof(boun));
    dp[0][0][0][0] = boun[0][0][0][0] = 1;
    for(int i = 0; i < n-1; i++) {
        for(int j = 0; j < 48; j++) {
            for(int k = 0; k < 2520; k++) {
                dp[i+1][j][k][1] += dp[i][j][k][0] + dp[i][j][k][1];
                for(int m = 1; m < 10; m++) {
                    dp[i+1][mp[lcm(lm[j],m)]][(k+m*p10)%2520][0] += dp[i][j][k][0];
                }
                for(int m = 1; m < v[i+1]; m++) {
                    boun[i+1][mp[lcm(lm[j],m)]][(k+m*p10)%2520][0] += dp[i][j][k][0];
                }
                if(v[i+1] == 0) {
                    boun[i+1][j][k][1] += boun[i][j][k][0] + boun[i][j][k][1];
                } else {
                    boun[i+1][j][k][1] += dp[i][j][k][0] + dp[i][j][k][1];
                    boun[i+1][mp[lcm(lm[j],v[i+1])]][(k+v[i+1]*p10)%2520][0] += boun[i][j][k][0];
                }
            }
        }
        p10 = p10 * 10;
    }
    int ans = 0;
    for(int i = 0; i < 48; i++) {
        for(int j = 0; j < 2520; j += lm[i]) ans += boun[n-1][i][j][0] + boun[n-1][i][j][1];
    }
    return ans;
}

int32_t main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    for(int i = 0; i < 4; i++) {
        for(int j = 0; j < 3; j++) {
            for(int k = 0; k < 2; k++) {
                for(int l = 0; l < 2; l++) {
                    lm.push_back(pow(2,i) * pow(3,j) * pow(5,k) * pow(7,l));
                }
            }
        }
    }
    sort(lm.begin(), lm.end());
    for(int i = 0; i < lm.size(); i++) mp[lm[i]] = i;
    int a, b;
    cin >> a >> b;
    cout << solve(b)-solve(a-1) << '\n';
}
