#include <bits/stdc++.h>
using namespace std;

int main(){
    ios_base::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    
    int n; cin >> n;
    string s; cin >> s;
    
    long long cL = 0, cLO = 0, cLOL = 0;
    for(char c : s){
        if(c == 'L'){
            cLOL += cLO;  // must come before cL update
            cL++;
        } else { // 'O'
            cLO += cL;
        }
    }
    
    cout << cLOL << '\n';
}