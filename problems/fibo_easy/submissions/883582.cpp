#include <bits/stdc++.h>
using namespace std;
#define int long long

int mod = 998244353;

signed main() {
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    int n;
    cin >> n;
    int a = 0, b = 1;
    for (int i = 0; i < n; ++i) {
		if(i ==n-1){
			cout << a << '\n'; 
			break;
		}
		int c = (a + b) % mod;
        a = b;
        b = c;
    }
}