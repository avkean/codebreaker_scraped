#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define all(v) (v).begin(), (v).end()
#define sz(x) (int)(x).size()

void solve() {
  	ll a, p;
  	cin >> a >>p;
  	if (a % p == 1){
  		cout << "1\n";
  	} else {
  	 cout << (a+1) % p << '\n';
  	}
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t = 1;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}