#include <bits/stdc++.h>
using namespace std;
#define int long long

int32_t main(){
    cin.tie(0);
    ios::sync_with_stdio(0);
    string x; cin >> x;
    int cnt = 0, ans = 0;
    for (int i = 0; i < x.size(); i++){
        if (x[i] != 'u'){cnt++; ans += cnt;}
        else cnt = 0;
    }
    cout << ans;
    return 0;
}