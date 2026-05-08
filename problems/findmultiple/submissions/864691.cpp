#include <bits/stdc++.h>
using namespace std;
#define int long long 
#define endl '\n'

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int a,b,c; cin >> a >> b >> c;
    if (a==c) cout << c;
    else if (a>c){
        if (a%c==0) cout << a;
        else if (c-(a%c) <= b-a) cout << a+c-(a%c);
        else cout << -1;
    }
    else {
        if (c<=b) cout << c;
        else cout << -1;
    }
}