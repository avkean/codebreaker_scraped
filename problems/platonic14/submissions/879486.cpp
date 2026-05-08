#include <iostream>
using namespace std;
#define ll long long
int main(){ 
    ll n, k; cin >> n >> k;
    if (n == 2) {
      cout << (k <= 1 ? "1\n1 2" : "0");
      return 0;
    }
    if (k >= (n+1)/2) {
        cout << 0;
        return 0;
    }
    cout << 1 << endl;
    for (ll i = k; i >= 1; i--) {
        for (ll num = i; num <= n; num += k) {
            cout << num << " ";
        }
    }

}