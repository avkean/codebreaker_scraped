#include <bits/stdc++.h>
using namespace std;

int main() {
	int N;
    cin>>N;
    int A[N],B[N],total= 0;
    for(int i = 0; i<N; i++){
        cin>>A[i];
        cin>>B[i];
        total+=B[i]; 
    }
    int dp[N+1][total+1][total+1];
    //i: consider up till ith lemond stand
    //j: revenue of stand 1
    //k: revenue of stand 2
    for(int i = 0; i<=N; i++){
        for(int j = 0; j<=total; j++){
            for(int k = 0; k<=total; k++){
                dp[i][j][k] = 10e8;
            }
        }
    }
    dp[0][0][0] = 0;
    for(int i = 1; i<=N; i++){
        for(int j = 0; j<=total; j++){
            for(int k = 0; k<=total; k++){
                int v1 = 10e8, v2 = 10e8,v3 = 10e8;
                //v1:the lemonade belongs to 1
                //v2: the lemonade belongs to 2
                //v3: the lemonade belongs to 3
                if(j-B[i-1]>=0){
                    if(A[i-1] == 1){
                        v1 = dp[i-1][j-B[i-1]][k];
                    }
                    else{
                        v1= dp[i-1][j-B[i-1]][k]+1;
                    }
                }
                if(k-B[i-1]>=0){
                    if(A[i-1] == 2){
                        v2 = dp[i-1][j][k-B[i-1]];
                    }
                    else{
                        v2 = dp[i-1][j][k-B[i-1]]+1;
                    }
                }
                if(A[i-1] == 3){
                    v3 = dp[i-1][j][k];
                }
                else{
                    v3 = dp[i-1][j][k]+1;
                }
                dp[i][j][k] = min({v1,v2,v3}); 
                //cout<<i<<" "<<j<<" "<<k<<" "<<dp[i][j][k]<<" "<<v1<<" "<<v2<<" "<<v3<<"\n";
            }
        }
    }
    if(total%3 == 0){
        if(dp[N][total/3][total/3] != 10e8){
            cout<<dp[N][total/3][total/3];
        }
        else{
            cout<<-1;
        }
    }
    else{
        cout<<-1;
    }
}
