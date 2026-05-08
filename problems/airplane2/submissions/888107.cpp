#include <bits/stdc++.h>
using namespace std;

#define ll long long

ll check(ll left, ll right){

}

int main() {
    ll h, w, k;
    cin >> h >> w >> k;
    h -= 1;

    vector<ll> cols(k + 1);
    cols[0] = 0;

    for (int i = 1; i <= k; i++) {
        cin >> cols[i];
    }

    sort(cols.begin() + 1, cols.end());
    

    vector<ll> diffs(k);

    for (int i = 1; i < k; i++) {
        diffs[i] = cols[i+1] - cols[i];
    }

    sort(diffs.begin() + 1, diffs.end());

    // for(int i = 1; i < k; i++){
    //     cout << diffs[i] << " ";
    // }

    vector<pair<ll, ll>> freq(k + 2, {0, 0});

    ll cnt = 0;

    //.first stores the column dif, .second stores the freq of that column dif

    for (int i = 1; i < k; i++) {
        if (cnt == 0 || freq[cnt].first != diffs[i]) {
            cnt++;
            freq[cnt].first = diffs[i];
            
        }
        freq[cnt].second++;
        //cout << freq[cnt].first << " " << freq[cnt].second << "\n";
    }

    for (int i = 1; i < cnt; i++) {
        ll gap = freq[i + 1].first - freq[i].first;

        ll cost = gap * freq[i].second;

        if (h >= cost){
            h -= cost;
            freq[i + 1].second += freq[i].second;
        } 
    
        else {
            ll ans = freq[i].first + h/freq[i].second;

            if (ans > 0) {
                cout << ans << '\n';
            } 
            else {
                cout << -1 << '\n';
            }

            return 0;
        }
    }

    if (cnt > 0 && freq[cnt].second > 0) {
        
        ll ans = freq[cnt].first + h / freq[cnt].second;

        if (ans > 0) cout << ans << '\n';
        else {cout << -1 << '\n';}

    } 
    
    else {
        cout << -1 << '\n';
    }

    return 0;
}