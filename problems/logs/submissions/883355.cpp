#include <bits/stdc++.h> 
using namespace std; 
#define int long long
const int maxN = 2e5; 
int n, k; 
int a[maxN + 5]; 

bool check(int mid){ 
    int need = 0; 
    for(int i = 1; i <= n; ++i){ 
        need += a[i]/mid; 
        if(a[i] % mid == 0){ 
            --need; 
        }
    } 
    if(need > k) return false; 
    return true; 
}
signed main(){ 
    ios_base::sync_with_stdio(false); 
    cin.tie(0); 
    cout.tie(0); 

    cin >> n >> k; 
    for(int i = 1; i <= n; ++i){ 
        cin >> a[i]; 
    } 
    
    int l = 1, r = *max_element(a + 1, a + n + 1); 
    int res = r; 
    while(l <= r){ 
        int mid = (l + r)/2; 
        if(check(mid)){ 
            res = mid; 
            r = mid - 1; 
        } else { 
            l = mid + 1; 
        }
    } 
    cout << res << '\n'; 
}