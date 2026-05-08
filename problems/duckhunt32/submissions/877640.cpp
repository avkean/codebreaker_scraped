#include <bits/stdc++.h>
using namespace std;
#define int long long
#define elif else if

signed main() {
	int n, count=0;
    cin >> n;

    vector <int> Vec(n);
    for (int i=0; i<n; i++){
        cin >> Vec[i];
    }

    for (int i=0; i<n-2; i++){
        for (int j=0; j<n-1-i; j++){
            for (int k=0; k<n-i-j; k++){
                if (Vec[i]*Vec[i+1+j] == Vec[i+2+j+k]){
                    count++;
                }
            }
        }
    }

    cout << count;
}
