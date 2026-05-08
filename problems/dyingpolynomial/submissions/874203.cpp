#include <bits/stdc++.h>
#define int long long
using namespace std;

int32_t main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    int t;
    cin >> t;
    while(t--){
        int a, b, c, d;
        cin >> a >> b >> c >> d;
        int low = 0, high = 100000;
        while (high - low > 1){
            int mid = (low + high) / 2;
            if (a * mid * mid * mid + b * mid * mid + c * mid >= d){
                high = mid;
            }
            else{
                low = mid;
            }
        }
        cout << high << "\n";
    }
    
    return 0;
}