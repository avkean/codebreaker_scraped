//read edi
#include <bits/stdc++.h>
using namespace std;
typedef long long int ll;
const ll maxb = 61;
const ll MOD = 998244353;

ll N,a1,a2,a3;
ll bin[maxb];
ll dp[maxb][10][10][10][2][2][2];//what the skidp

int main(){
    ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    cin >> N >> a1 >> a2 >> a3;

    ll bit = 0;
    for(int i=0;i<maxb;i++){
        if(N&(1ll<<i)){
            bin[i] = 1;
            bit = i;
        }
        else bin[i] = 0;
    }

    ll add = (1ll<<bit);
    dp[bit][0][0][0][0][0][0] = 1; //(0,0,0)
    dp[bit][0][add%a2][add%a3][0][1][1] = 1; //(0,1,1)
    dp[bit][add%a1][0][add%a3][1][0][1] = 1; //(1,0,1)
    dp[bit][add%a1][add%a2][0][1][1][0] = 1; //(1,1,0)

    for(int i=bit-1;i>=0;i--){
        add = 1ll<<i; 

        //(0,0,0)
        if(bin[i]==1){
            for(ll r1=0;r1<10;r1++) for(ll r2=0;r2<10;r2++) for(ll r3=0;r3<10;r3++){
                for(int d1=0;d1<2;d1++) for(int d2=0;d2<2;d2++) for(int d3=0;d3<2;d3++){
                    dp[i][r1][r2][r3][0][0][0] += dp[i+1][r1][r2][r3][d1][d2][d3];
                    dp[i][r1][r2][r3][0][0][0] %= MOD;
                }
            }
        }
        else{
            for(ll r1=0;r1<10;r1++) for(ll r2=0;r2<10;r2++) for(ll r3=0;r3<10;r3++){
                for(int d1=0;d1<2;d1++) for(int d2=0;d2<2;d2++) for(int d3=0;d3<2;d3++){
                    dp[i][r1][r2][r3][d1][d2][d3] += dp[i+1][r1][r2][r3][d1][d2][d3];
                    dp[i][r1][r2][r3][d1][d2][d3] %= MOD;
                }
            }
        }
        //(0,1,1)
        if(bin[i]==1){
            for(ll r1=0;r1<10;r1++) for(ll r2=0;r2<10;r2++) for(ll r3=0;r3<10;r3++){
                for(int d1=0;d1<2;d1++) for(int d2=0;d2<2;d2++) for(int d3=0;d3<2;d3++){
                    dp[i][r1][(r2+add)%a2][(r3+add)%a3][0][d2][d3] += dp[i+1][r1][r2][r3][d1][d2][d3];
                    dp[i][r1][(r2+add)%a2][(r3+add)%a3][0][d2][d3] %= MOD;
                }
            }
        }
        else{
            for(ll r1=0;r1<10;r1++) for(ll r2=0;r2<10;r2++) for(ll r3=0;r3<10;r3++){
                for(int d1=0;d1<2;d1++){
                    dp[i][r1][(r2+add)%a2][(r3+add)%a3][d1][0][0] += dp[i+1][r1][r2][r3][d1][0][0];
                    dp[i][r1][(r2+add)%a2][(r3+add)%a3][d1][0][0] %= MOD;
                }
            }
        }
        //(1,0,1)
        if(bin[i]==1){
            for(ll r1=0;r1<10;r1++) for(ll r2=0;r2<10;r2++) for(ll r3=0;r3<10;r3++){
                for(int d1=0;d1<2;d1++) for(int d2=0;d2<2;d2++) for(int d3=0;d3<2;d3++){
                    dp[i][(r1+add)%a1][r2][(r3+add)%a3][d1][0][d3] += dp[i+1][r1][r2][r3][d1][d2][d3];
                    dp[i][(r1+add)%a1][r2][(r3+add)%a3][d1][0][d3] %= MOD;
                }
            }
        }
        else{
            for(ll r1=0;r1<10;r1++) for(ll r2=0;r2<10;r2++) for(ll r3=0;r3<10;r3++){
                for(int d2=0;d2<2;d2++){
                    dp[i][(r1+add)%a1][r2][(r3+add)%a3][0][d2][0] += dp[i+1][r1][r2][r3][0][d2][0];
                    dp[i][(r1+add)%a1][r2][(r3+add)%a3][0][d2][0] %= MOD;
                }
            }            
        }
        //(1,1,0)
        if(bin[i]==1){
            for(ll r1=0;r1<10;r1++) for(ll r2=0;r2<10;r2++) for(ll r3=0;r3<10;r3++){
                for(int d1=0;d1<2;d1++) for(int d2=0;d2<2;d2++) for(int d3=0;d3<2;d3++){
                    dp[i][(r1+add)%a1][(r2+add)%a2][r3][d1][d2][0] += dp[i+1][r1][r2][r3][d1][d2][d3];
                    dp[i][(r1+add)%a1][(r2+add)%a2][r3][d1][d2][0] %= MOD;
                }
            }
        }
        else{
            for(ll r1=0;r1<10;r1++) for(ll r2=0;r2<10;r2++) for(ll r3=0;r3<10;r3++){
                for(int d3=0;d3<2;d3++){
                    dp[i][(r1+add)%a1][(r2+add)%a2][r3][0][0][d3] += dp[i+1][r1][r2][r3][0][0][d3];
                    dp[i][(r1+add)%a1][(r2+add)%a2][r3][0][0][d3] %= MOD;
                }
            }
        }
    }

    ll ans = 0;
    for(int d1=0;d1<2;d1++) for(int d2=0;d2<2;d2++) for(int d3=0;d3<2;d3++){
        ans += dp[0][0][0][0][d1][d2][d3];
        ans %= MOD;
    }
    ans = (ans-1+MOD)%MOD;
    ans -= (N/lcm(a1,a2))%MOD;ans = (ans+MOD)%MOD;
    ans -= (N/lcm(a2,a3))%MOD;ans = (ans+MOD)%MOD;
    ans -= (N/lcm(a1,a3))%MOD;ans = (ans+MOD)%MOD;
    cout << ans << '\n';
}