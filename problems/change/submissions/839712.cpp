#include <bits/stdc++.h>
using namespace std;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int fi, te, tw, fif, g;
    cin >> fi >> te >> tw >> fif >> g;

    int best[4] = {0,0,0,0};
    int minCoins = INT_MAX;

    // Try taking max 50c coins, or max-1 (if >0)
    for(int f50 = min(fif, g/50); f50 >= max(0, min(fif, g/50)-1); f50--) {
        int rem = g - f50*50;
        int t20 = min(tw, rem/20);
        rem -= t20*20;
        int t10 = min(te, rem/10);
        rem -= t10*10;
        if(rem % 5 != 0) continue;
        int t5 = rem/5;
        if(t5 > fi) continue;

        int total = t5 + t10 + t20 + f50;
        if(total < minCoins){
            minCoins = total;
            best[0] = t5;
            best[1] = t10;
            best[2] = t20;
            best[3] = f50;
        }
    }

    if(minCoins == INT_MAX) cout << -1 << "\n";
    else cout << best[0] << " " << best[1] << " " << best[2] << " " << best[3] << " " << minCoins << "\n";

    return 0;
}