#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);

    int n; cin >> n;

    vector <int> arra;
    for (int i = 0; i < n; i++){
        int a; cin >> a;
        arra.push_back(a);
    }

    vector <int> arrb;
    for (int i = 0; i < n; i++){
        int b; cin >> b;
        arrb.push_back(b);
    }

    int count = 0;
    for (int i = 0; i < n; i++){
        if (arra[i] == arrb[i]){
            count++;
        }
    }

    cout << count;
}