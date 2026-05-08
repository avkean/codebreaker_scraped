#include <bits/stdc++.h>
using namespace std;
#define int long long
#define elif else if

signed main() {
	int n, k, temp=0, count=0;
    cin >> n >> k;
    
    vector <int> Vec(n);
    for (int i=0; i<n; i++){
        cin >> Vec[i];
    }

    for (int i=0; i<n; i++){
        if (Vec[i]>temp){
            count++;
        }
        else{
            temp--;
        }
        temp++;
    }

    cout << count;
}
