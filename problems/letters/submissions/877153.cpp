#include <bits/stdc++.h>
using namespace std;

unsigned long long dp[30][1000005];
int main() {
 
    
    string s;
    getline(cin, s);
    for(int i = 0; i <= s.length(); i++){
        for(int l = 0; l <= 26; l++) {
            char c = 'A' + l - 1;
            if (l == 0){
                dp[l][i] = 1;
            }
            else if(i == 0){
                dp[l][i] = 0;
            }
            else if(c == s[i-1] || (c+32) == s[i-1]){
                dp[l][i]= dp[l][i-1] + dp[l-1][i-1];
            } else {
                dp[l][i]= dp[l][i-1];
            }
           
        }
    }


       cout << dp[26][s.length()];
}
  