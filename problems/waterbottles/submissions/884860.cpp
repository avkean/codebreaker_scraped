#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define all(v) (v).begin(), (v).end()
#define sz(x) (int)(x).size()

void solve() {
    ll int h,w,k;
    cin >> h >> w >> k;
    ll int bottles, total=0, deduct;
    for (int i=0; i<h*w; i++){
        cin >> bottles;
        total += bottles;
    }
    deduct = 2*(h-1)*(w-1)+h+w-2;
    deduct *= k;
    total -= deduct;
    cout << total << "\n";
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    int t = 1;
    // cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}