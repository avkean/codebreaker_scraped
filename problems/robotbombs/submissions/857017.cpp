#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    string s;
    cin >> n >> s;

    int ans = 1; 
    int cntL = 0;
    int cntR = 0;

    for(char c : s){
        if(c == 'L'){
            cntL++;
        } 
        else if(c == 'R'){
            cntR++;
        } 
        else{ 
            ans += max(cntL, cntR); 
            ans += 1;               
            cntL = 0;
            cntR = 0;
        }
    }

    ans += max(cntL, cntR);
    cout << ans << '\n';
}
