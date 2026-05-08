#include<bits/stdc++.h>
using namespace std;
#define ll long long
const ll MOD = 676767676;
int n, cnt;
int h[85];
ll dp[85][85][85];

int main(){
    cin.tie(0)->sync_with_stdio(0);
    cin>>n;
    for(int i=0;i<n;i++) {
        cin>>h[i];
    }
    for(int i=0;i<n;i++){
        for(int j=0;j<i;j++){
            if(i!=j){
                dp[2][i][j] = 1;
                cnt++;
            }
        }   
    } 
    cout<<(n%MOD)<<" "<<(cnt%MOD)<<" ";
    for(int l=3;l<=n;l++){
        ll sum = 0;
        for(int i=0;i<n;i++){
            for(int j=0;j<i;j++){
                for(int k=0;k<j;k++){
                    int d1 = h[i]-h[j];
                    int d2 = h[j]-h[k];
                    if(d1==d2){
                        dp[l][i][j] = (dp[l][i][j]+ dp[l-1][j][k])%MOD;
                    }
                }
                sum = (sum+ dp[l][i][j])%MOD;
            }
        }
        cout<<sum<<" ";
    }
    
}