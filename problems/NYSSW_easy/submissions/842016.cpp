#include <bits/stdc++.h>
using namespace std;
using ll = long long;


int main(){
    int n;
    cin >> n;
    vector <int> A(n);
    for (int i =0; i < n; i++) cin >> A[i];

    vector <ll> B(n);
    for (int i = 0; i < n; i++){
        int r = max(i+1, A[i]);
        int l = min(i+1, A[i]);
        B[i] = ll(l) * (n-r+1);
    }

    vector <ll> pf(n+1, 0);
    for (int i = 1; i < n+1; i++){
        pf[i] = pf[i-1] + B[i-1];
    }


    int q;
    cin >> q;
    for (int i = 0; i < q; i++){
        ll l, r, x;
        cin >> l >> r >> x;
        auto it = lower_bound(pf.begin(), pf.end(), pf[l-1] + x) - pf.begin();
        if (it <= r){
            cout << it << '\n';
        }
        else{
            cout << -1 << '\n';
        }
    }
    

}