#include <bits/stdc++.h>
using namespace std;

int32_t main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    int n; long double w, total = 0;
    cin >> n >> w;
    vector<tuple<long double,long double,long double>> items(n);
    for (int i = 0; i < n; i++){
        long double weight, value;
        cin >> weight >> value;
        items[i] = {value / weight, weight, value};
    }
    // cout << fixed;
    // cout << setprecision(10);
    // for (int i = 0; i < n; i++){
    //     cout << get<0>(items[i]) << " " << get<1>(items[i]) << " " << get<2>(items[i]) << "\n";
    // }
    sort(items.rbegin(), items.rend());
    for (int i = 0; i < n; i++){
        // if (w <= 0) break;
        if (get<1>(items[i]) >= w){
            total += get<2>(items[i]) * (w / get<1>(items[i]));
            break;
        } else {
            total += get<2>(items[i]);
            w -= get<1>(items[i]);
        }
    }
    cout << fixed;
    cout << setprecision(10);
    cout << total;

    return 0;
}