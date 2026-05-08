#include <iostream>
#include <cstring> 
#pragma GCC optimize("O3")
#define int long long 
using namespace std;
int n;
int memo[5005][5005]; // idx, left
int a[5005],b[5005];
main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cin>>n;
    for (int i=0;i<=n;i++){
        for (int j=0;j<=n;j++){
            memo[i][j] = 1e14;
        }
    }
    for (int i=0;i<n;i++){
        cin>>a[i];
    }
    for (int j=0;j<n;j++){
        cin>>b[j];
        b[j]++;
    }
    memo[0][0] = 0;
    for (int i=0;i<n;i++){ // idx 
        for (int j=0;j<n;j++){ // num 
            memo[i+1][j] = min(memo[i][j],memo[i+1][j]);
            memo[i+1][min(j+b[i],n)] = min(memo[i+1][min(j+b[i],n)], memo[i][j] + a[i]);
        }
    }
    int ans = 1e14;

    for (int i=0;i<=n;i++){
        ans = min(memo[i][n],ans);
    }
    cout << ans;
    

}