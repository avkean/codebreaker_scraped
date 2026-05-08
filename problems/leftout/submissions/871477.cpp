#include <bits/stdc++.h>
#define int long long 
using namespace std;

int n, q;
int a;

signed main () {
    ios_base::sync_with_stdio(0);
    cin.tie(0); 

    cin >> q >> n;

    if (n == 0) {
        for (int i = 1; i <= q; i++) {
            cout << i << " ";
        }
        return 0;
    }

    int arr[n];
    bool arr2[q+1];

    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    for (int i = 0; i < q; i++) {
        arr2[i] = false;
    }

    for (int i = 0; i < n; i++) {
        a = arr[i];
        arr2[a-1] = true;
    }

    for (int i = 0; i < q; i++) {
        if (arr2[i] == false) {
            cout << i+1 << " ";
        }
    }
}
