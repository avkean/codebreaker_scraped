#include <bits/stdc++.h>
using namespace std;
#define int long long

int32_t main(){
    cin.tie(0);
    ios::sync_with_stdio(0);
    vector <bool> v (1000010, 1);
    v[0] = v[1] = 0;
    for (int i = 3; i*i <= 1000010; i += 2){
        if (!v[i]) continue;
        for (int j = i*i; j <= 1000010;  j+= i) v[j] = 0;
    }
    int n; cin >> n;
    while (n--){
        int x; cin >> x;
        if (x % 2 == 0 and x != 2) cout << 0 << " ";
        else if (x > 1000010) cout << 0 << " ";
        else cout << v[x] << " ";
    }
    return 0;
}