#include <bits/stdc++.h>
using namespace std;
#define int long long

signed main(){
    int n,a,b; 
    a= 0;
    b=1;
    cin >> n;
    cout << a << endl;
    for (int i = 1;i<n+1;i++){
        int temp = a;
        a = b;
        b = (temp + a)%998244353;
        cout << a<< "\n";
    }
}