#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main(){
    int n;
    cin >> n;
    vector<ll> A(n);

    for (int i =0 ; i < n; i++) cin >> A[i];
	
	    if (n == 1){
        if (A[0] <= 1){
            cout << 1;
        }
        else{
            cout << 0;
        }
        return 0;
    }
	
    vector<ll> pf(n, A[0]), sf(n, A[n-1]);

    for (int i =1; i < n; i++){
        pf[i] = pf[i-1] + A[i];
    }
    for (int i = n -2 ; i >= 0; i--){
        sf[i] = sf[i+1] + A[i];
    }

    int ans = 0;

    for (int i = 0; i < n; i++){
        if (pf[i] <= pf[n-1] - pf[i]){
            int it = upper_bound(pf.begin(), pf.end(), 2*pf[i] + 1) - pf.begin();
            ans = max(ans, min(it, n));
        }
    }

    reverse(sf.begin(), sf.end());

    for (int i = 0; i < n; i++){
        if (sf[i] <= sf[n-1] - sf[i]){
            int it = upper_bound(sf.begin(), sf.end(), 2*sf[i] + 1) - sf.begin();
            ans = max(ans, min(it, n));
        }
    }

    cout << ans;
}